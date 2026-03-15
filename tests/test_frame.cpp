#include <iostream>
#include <modbus/modbus_frame.hpp>

using namespace modbus::protocol;

int main()
{
    modbus::protocol::CModBusFrame request(
        0x01,
        0x03,
        {0x00,0x00,0x00,0x02}
    );

    auto bytes = request.to_bytes();

    std::cout << "Serialized frame: ";

    for(auto b : bytes)
        std::cout << std::hex << (int)b << " ";

    std::cout << std::endl;

    auto parsed = modbus::protocol::CModBusFrame::from_bytes(bytes);

    std::cout << "Address: " << (int)parsed.m_address << std::endl;
    std::cout << "Function: " << (int)parsed.m_function_code << std::endl;

}