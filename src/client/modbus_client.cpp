#include "modbus/modbus_client.hpp"
#include "modbus/modbus_types.hpp"
#include "modbus/modbus_exception.hpp"
#include "modbus/modbus_endian.hpp"

namespace modbus
{

CModBusClient::CModBusClient(protocol::ITransport& transport, uint8_t server_address)
    : m_transport(transport), m_server_address(server_address) {}

/* ── Helpers ───────────────────────────────────────────────────── */

protocol::CModBusFrame CModBusClient::send_and_receive(
    const protocol::CModBusFrame& request)
{
    m_transport.send(request.to_bytes());
    auto resp = protocol::CModBusFrame::from_bytes(m_transport.receive());
    check_exception_response(resp);
    return resp;
}

void CModBusClient::check_exception_response(
    const protocol::CModBusFrame& response)
{
    if (response.m_function_code & EXCEPTION_FLAG)
    {
        uint8_t ec = response.m_data.empty() ? 0 : response.m_data[0];
        std::string msg;
        switch (ec)
        {
        case exception_code::ILLEGAL_FUNCTION:      msg = "Illegal Function";      break;
        case exception_code::ILLEGAL_DATA_ADDRESS:  msg = "Illegal Data Address";  break;
        case exception_code::ILLEGAL_DATA_VALUE:    msg = "Illegal Data Value";    break;
        case exception_code::SERVER_DEVICE_FAILURE: msg = "Server Device Failure"; break;
        default: msg = "Unknown exception"; break;
        }
        throw ModbusException(ec, "Server exception: " + msg);
    }
}

/* ── Helper: unpack bit-response (coils / discrete inputs) ─────  */

static std::vector<bool> unpack_bits(const protocol::CModBusFrame& resp,
                                     uint16_t qty)
{
    std::vector<bool> out;
    uint8_t bc = resp.m_data[0];
    for (uint8_t bi = 0; bi < bc; ++bi)
        for (uint8_t bit = 0; bit < 8; ++bit)
        {
            if (out.size() >= qty) return out;
            out.push_back((resp.m_data[1 + bi] >> bit) & 0x01);
        }
    return out;
}

/* ── Helper: unpack register response ──────────────────────────  */

static std::vector<uint16_t> unpack_registers(
    const protocol::CModBusFrame& resp)
{
    std::vector<uint16_t> vals;
    for (size_t i = 1; i + 1 < resp.m_data.size(); i += 2)
        vals.push_back(utils::decode_uint16_be(resp.m_data, i));
    return vals;
}

/* ── Helper: build simple 4-byte request data (addr + qty/value)  */

static std::vector<uint8_t> make_addr_qty(uint16_t a, uint16_t b)
{
    std::vector<uint8_t> d;
    utils::encode_uint16_be(d, a);
    utils::encode_uint16_be(d, b);
    return d;
}

/* ── FC 0x01 ───────────────────────────────────────────────────── */
std::vector<bool> CModBusClient::read_coils(uint16_t addr, uint16_t qty)
{
    auto resp = send_and_receive({m_server_address,
        function_code::READ_COILS, make_addr_qty(addr, qty)});
    return unpack_bits(resp, qty);
}

/* ── FC 0x02 ───────────────────────────────────────────────────── */
std::vector<bool> CModBusClient::read_discrete_inputs(uint16_t addr,
                                                       uint16_t qty)
{
    auto resp = send_and_receive({m_server_address,
        function_code::READ_DISCRETE_INPUTS, make_addr_qty(addr, qty)});
    return unpack_bits(resp, qty);
}

/* ── FC 0x03 ───────────────────────────────────────────────────── */
std::vector<uint16_t> CModBusClient::read_holding_registers(
    uint16_t addr, uint16_t qty)
{
    auto resp = send_and_receive({m_server_address,
        function_code::READ_HOLDING_REGISTERS, make_addr_qty(addr, qty)});
    return unpack_registers(resp);
}

/* ── FC 0x04 ───────────────────────────────────────────────────── */
std::vector<uint16_t> CModBusClient::read_input_registers(
    uint16_t addr, uint16_t qty)
{
    auto resp = send_and_receive({m_server_address,
        function_code::READ_INPUT_REGISTERS, make_addr_qty(addr, qty)});
    return unpack_registers(resp);
}

/* ── FC 0x05 ───────────────────────────────────────────────────── */
void CModBusClient::write_single_coil(uint16_t addr, bool value)
{
    send_and_receive({m_server_address, function_code::WRITE_SINGLE_COIL,
        make_addr_qty(addr, value ? COIL_ON : COIL_OFF)});
}

/* ── FC 0x06 ───────────────────────────────────────────────────── */
void CModBusClient::write_single_register(uint16_t addr, uint16_t value)
{
    send_and_receive({m_server_address, function_code::WRITE_SINGLE_REGISTER,
        make_addr_qty(addr, value)});
}

/* ── FC 0x0F ───────────────────────────────────────────────────── */
void CModBusClient::write_multiple_coils(uint16_t addr,
    const std::vector<bool>& values)
{
    uint16_t qty = static_cast<uint16_t>(values.size());
    uint8_t  bc  = static_cast<uint8_t>((qty + 7) / 8);

    std::vector<uint8_t> data;
    utils::encode_uint16_be(data, addr);
    utils::encode_uint16_be(data, qty);
    data.push_back(bc);

    for (uint8_t bi = 0; bi < bc; ++bi)
    {
        uint8_t byte_val = 0;
        for (uint8_t bit = 0; bit < 8; ++bit)
        {
            uint16_t idx = bi * 8 + bit;
            if (idx < qty && values[idx])
                byte_val |= (1 << bit);
        }
        data.push_back(byte_val);
    }

    send_and_receive({m_server_address,
        function_code::WRITE_MULTIPLE_COILS, data});
}

/* ── FC 0x10 ───────────────────────────────────────────────────── */
void CModBusClient::write_multiple_registers(uint16_t addr,
    const std::vector<uint16_t>& values)
{
    uint16_t qty = static_cast<uint16_t>(values.size());
    uint8_t  bc  = static_cast<uint8_t>(qty * 2);

    std::vector<uint8_t> data;
    utils::encode_uint16_be(data, addr);
    utils::encode_uint16_be(data, qty);
    data.push_back(bc);

    for (auto v : values)
        utils::encode_uint16_be(data, v);

    send_and_receive({m_server_address,
        function_code::WRITE_MULTIPLE_REGISTERS, data});
}

} // namespace modbus