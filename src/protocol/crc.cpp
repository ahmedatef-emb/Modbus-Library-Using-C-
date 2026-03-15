#include "modbus/modbus_crc.hpp"

namespace modbus::protocol
{

uint16_t compute_modbus_rtu_crc16(const std::vector<uint8_t>& frame_bytes)
{
    constexpr uint16_t initial_crc= 0xFFFF;
    constexpr uint16_t polynomial=  0xA001;

    uint16_t crc = initial_crc;

    for(uint8_t byte: frame_bytes)
    {
        crc ^= byte;

        for(int bit= 0; bit <8 ; ++bit)
        {
            bool lsb_is_set = crc & 0x0001;

            crc >>= 1;

            if(lsb_is_set)
            {
                crc ^= polynomial;

            }
        }

    }
    return crc;

}

std::vector<uint8_t> append_modbus_rtu_crc16(std::vector<uint8_t>& frame_bytes)
{
    std::vector<uint8_t> frame=frame_bytes;

    uint16_t crc = compute_modbus_rtu_crc16(frame_bytes);

    uint8_t crc_low  = crc & 0xFF;
    uint8_t crc_high = (crc >> 8) & 0xFF;
    
    frame.push_back(crc_low);
    frame.push_back(crc_high);

    return frame;
 
}







bool verify_modbus_rtu_crc16(const std::vector<uint8_t>& frame_with_crc)
{
    if(frame_with_crc.size() < 3)
        return false;
    
    std::vector<uint8_t> data(frame_with_crc.begin(),frame_with_crc.end()-2);

    uint16_t received_crc = frame_with_crc[frame_with_crc.size() - 2] |
                            frame_with_crc[frame_with_crc.size() - 1] <<8;


    uint16_t computed_crc = compute_modbus_rtu_crc16(data);

    return received_crc == computed_crc;


}



}