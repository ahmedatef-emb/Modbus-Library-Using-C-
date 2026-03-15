/**
 * @file  test_client.cpp
 * @brief Quick smoke-test: connects and reads registers.
 */
#include <iostream>
#include "modbus/modbus_client.hpp"
#include "modbus/modbus_exception.hpp"
#include "modbus/tcp_transport.hpp"

int main()
{
    try
    {
        std::cout << "Modbus client test – connecting to localhost:1502..."
                  << std::endl;

        modbus::TcpClientTransport transport("127.0.0.1", 1502);
        modbus::CModBusClient client(transport, 1);

        auto values = client.read_holding_registers(0, 3);

        std::cout << "Read " << values.size() << " registers:" << std::endl;
        for (size_t i = 0; i < values.size(); ++i)
            std::cout << "  [" << i << "] = " << values[i] << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}