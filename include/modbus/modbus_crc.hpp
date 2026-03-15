#pragma once 

#include <cstdint>
#include <vector>



namespace modbus::protocol
{
    uint16_t compute_modbus_rtu_crc16(const std::vector<uint8_t>& frame_bytes);

    std::vector<uint8_t> append_modbus_rtu_crc16(std::vector<uint8_t>& frame_bytes);

    bool verify_modbus_rtu_crc16(const std::vector<uint8_t>& frame_with_crc);



}
