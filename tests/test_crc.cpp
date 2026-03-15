#include <iostream>
#include "modbus/modbus_crc.hpp"

int main()
{
    std::vector<uint8_t> request =
    {
        0x01, 0x03, 0x00, 0x00, 0x00, 0x02
    };

    auto frame = modbus::protocol::append_modbus_rtu_crc16(request);

    if (modbus::protocol::verify_modbus_rtu_crc16(frame))
    {
        std::cout << "CRC is valid\n";
    }
}