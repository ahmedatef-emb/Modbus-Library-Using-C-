/**
 * @file  test_server.cpp
 * @brief Quick smoke-test: starts a Modbus TCP server.
 */
#include <iostream>
#include "modbus/modbus_server.hpp"
#include "modbus/modbus_register_map.hpp"
#include "modbus/tcp_transport.hpp"

int main()
{
    try
    {
        std::cout << "Starting Modbus TCP server test..." << std::endl;

        modbus::CModBusRegisterMap<100, 50, 64, 32> registers;
        registers.write_holding_register(0, 0xABCD);

        modbus::TcpServerTransport transport(1502);
        modbus::protocol::CModBusServer server(transport, registers, 1);
        server.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}