#include "modbus/modbus_frame.hpp"
#include "modbus/modbus_crc.hpp"
#include <stdexcept>


/*
+------------+-------------+------------------+---------+
| Address    | Function    | Data (0..252 B)  | CRC16   |
| 1 byte     | 1 byte      | Variable         | 2 bytes |
+------------+-------------+------------------+---------+
*/

namespace modbus::protocol
{

std::vector<uint8_t> CModBusFrame::to_bytes() const
{
    std::vector<uint8_t> frame;

    frame.push_back(m_address);
    frame.push_back(m_function_code);
    frame.insert(frame.end(),m_data.begin(),m_data.end());

    return modbus::protocol::append_modbus_rtu_crc16(frame);



}
CModBusFrame CModBusFrame::from_bytes(const std::vector<uint8_t>& raw_frame)
{
    if(raw_frame.size() < 4)
        throw std::runtime_error("Invalid Modbus Frame Size");

    if(!validate_crc(raw_frame))
        throw std::runtime_error("CRC Check Failed");

    
    CModBusFrame frame;

    frame.m_address = raw_frame[0];
    frame.m_function_code = raw_frame[1];

    frame.m_data = std::vector<uint8_t>((raw_frame.begin() + 2) , (raw_frame.end()) -2);

    return frame;




}
bool CModBusFrame::validate_crc(const std::vector<uint8_t>& raw_frame)
{

    return modbus::protocol::verify_modbus_rtu_crc16(raw_frame);

}
}