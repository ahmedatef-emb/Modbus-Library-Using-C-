#include "modbus/modbus_functions.hpp"
#include "modbus/modbus_types.hpp"
#include "modbus/modbus_exception.hpp"
#include "modbus/modbus_endian.hpp"

namespace modbus::protocol
{

ModbusFunctionHandler::ModbusFunctionHandler(IRegisterMap& map)
    : m_register_map(map) {}

CModBusFrame ModbusFunctionHandler::process_request(const CModBusFrame& request)
{
    try
    {
        switch (request.m_function_code)
        {
        case function_code::READ_COILS:
            return handle_read_coils(request);
        case function_code::READ_DISCRETE_INPUTS:
            return handle_read_discrete_inputs(request);
        case function_code::READ_HOLDING_REGISTERS:
            return handle_read_holding_registers(request);
        case function_code::READ_INPUT_REGISTERS:
            return handle_read_input_registers(request);
        case function_code::WRITE_SINGLE_COIL:
            return handle_write_single_coil(request);
        case function_code::WRITE_SINGLE_REGISTER:
            return handle_write_single_register(request);
        case function_code::WRITE_MULTIPLE_COILS:
            return handle_write_multiple_coils(request);
        case function_code::WRITE_MULTIPLE_REGISTERS:
            return handle_write_multiple_registers(request);
        default:
            return make_exception_response(request.m_address,
                request.m_function_code, exception_code::ILLEGAL_FUNCTION);
        }
    }
    catch (const ModbusException& e)
    {
        return make_exception_response(request.m_address,
            request.m_function_code, e.code());
    }
}

/* ── Helper: pack coils / discrete inputs into bytes ───────────── */
static std::vector<uint8_t> pack_bits(IRegisterMap& map,
    uint16_t start, uint16_t qty, bool coils)
{
    uint8_t byte_count = static_cast<uint8_t>((qty + 7) / 8);
    std::vector<uint8_t> out;
    out.push_back(byte_count);

    for (uint8_t bi = 0; bi < byte_count; ++bi)
    {
        uint8_t byte_val = 0;
        for (uint8_t bit = 0; bit < 8; ++bit)
        {
            uint16_t idx = bi * 8 + bit;
            if (idx >= qty) break;
            bool val = coils ? map.read_coil(start + idx)
                             : map.read_discrete_input(start + idx);
            if (val) byte_val |= (1 << bit);
        }
        out.push_back(byte_val);
    }
    return out;
}

/* ── FC 0x01: Read Coils ───────────────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_read_coils(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);

    if (qty == 0 || qty > 2000)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity");
    if (start + qty > m_register_map.coil_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    auto data = pack_bits(m_register_map, start, qty, true);
    return CModBusFrame(req.m_address, req.m_function_code, data);
}

/* ── FC 0x02: Read Discrete Inputs ─────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_read_discrete_inputs(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);

    if (qty == 0 || qty > 2000)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity");
    if (start + qty > m_register_map.discrete_input_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    auto data = pack_bits(m_register_map, start, qty, false);
    return CModBusFrame(req.m_address, req.m_function_code, data);
}

/* ── FC 0x03: Read Holding Registers ───────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_read_holding_registers(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);

    if (qty == 0 || qty > 125)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity");
    if (start + qty > m_register_map.holding_register_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    std::vector<uint8_t> data;
    data.push_back(static_cast<uint8_t>(qty * 2));
    for (uint16_t i = 0; i < qty; ++i)
        utils::encode_uint16_be(data, m_register_map.read_holding_register(start + i));

    return CModBusFrame(req.m_address, req.m_function_code, data);
}

/* ── FC 0x04: Read Input Registers ─────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_read_input_registers(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);

    if (qty == 0 || qty > 125)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity");
    if (start + qty > m_register_map.input_register_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    std::vector<uint8_t> data;
    data.push_back(static_cast<uint8_t>(qty * 2));
    for (uint16_t i = 0; i < qty; ++i)
        utils::encode_uint16_be(data, m_register_map.read_input_register(start + i));

    return CModBusFrame(req.m_address, req.m_function_code, data);
}

/* ── FC 0x05: Write Single Coil ────────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_write_single_coil(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t addr = utils::decode_uint16_be(req.m_data, 0);
    uint16_t val  = utils::decode_uint16_be(req.m_data, 2);

    if (val != COIL_ON && val != COIL_OFF)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad coil value");

    m_register_map.write_coil(addr, val == COIL_ON);
    return req;                                     // echo
}

/* ── FC 0x06: Write Single Register ────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_write_single_register(const CModBusFrame& req)
{
    if (req.m_data.size() < 4)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t addr = utils::decode_uint16_be(req.m_data, 0);
    uint16_t val  = utils::decode_uint16_be(req.m_data, 2);

    m_register_map.write_holding_register(addr, val);
    return req;                                     // echo
}

/* ── FC 0x0F: Write Multiple Coils ─────────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_write_multiple_coils(const CModBusFrame& req)
{
    if (req.m_data.size() < 5)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);
    uint8_t  bc    = req.m_data[4];

    uint8_t expected = static_cast<uint8_t>((qty + 7) / 8);
    if (qty == 0 || qty > 0x07B0 || bc != expected ||
        req.m_data.size() < 5u + bc)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity/bytes");

    if (start + qty > m_register_map.coil_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    for (uint16_t i = 0; i < qty; ++i)
    {
        bool v = (req.m_data[5 + i / 8] >> (i % 8)) & 0x01;
        m_register_map.write_coil(start + i, v);
    }

    std::vector<uint8_t> resp;
    utils::encode_uint16_be(resp, start);
    utils::encode_uint16_be(resp, qty);
    return CModBusFrame(req.m_address, req.m_function_code, resp);
}

/* ── FC 0x10: Write Multiple Registers ─────────────────────────── */
CModBusFrame ModbusFunctionHandler::handle_write_multiple_registers(const CModBusFrame& req)
{
    if (req.m_data.size() < 5)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad length");

    uint16_t start = utils::decode_uint16_be(req.m_data, 0);
    uint16_t qty   = utils::decode_uint16_be(req.m_data, 2);
    uint8_t  bc    = req.m_data[4];

    if (qty == 0 || qty > 123 || bc != qty * 2 ||
        req.m_data.size() < 5u + bc)
        throw ModbusException(exception_code::ILLEGAL_DATA_VALUE, "Bad quantity/bytes");

    if (start + qty > m_register_map.holding_register_count())
        throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS, "Out of range");

    for (uint16_t i = 0; i < qty; ++i)
        m_register_map.write_holding_register(
            start + i, utils::decode_uint16_be(req.m_data, 5 + i * 2));

    std::vector<uint8_t> resp;
    utils::encode_uint16_be(resp, start);
    utils::encode_uint16_be(resp, qty);
    return CModBusFrame(req.m_address, req.m_function_code, resp);
}

/* ── Exception Response Builder ────────────────────────────────── */
CModBusFrame ModbusFunctionHandler::make_exception_response(
    uint8_t address, uint8_t function_code, uint8_t exc_code)
{
    return CModBusFrame(address,
        static_cast<uint8_t>(function_code | EXCEPTION_FLAG),
        { exc_code });
}

} // namespace modbus::protocol