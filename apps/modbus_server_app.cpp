/**
 * @file  modbus_server_app.cpp
 * @brief Demo Modbus RTU Server over TCP.
 *
 * Demonstrates:
 *   - Compile-time register map configuration
 *   - Pre-populating registers with sample data
 *   - Running the server on a TCP socket (localhost:1502)
 *
 * Usage:  modbus_server.exe
 *   Then start modbus_client.exe in another terminal.
 */

#include <iostream>
#include "modbus/modbus_server.hpp"
#include "modbus/modbus_register_map.hpp"
#include "modbus/tcp_transport.hpp"

int main()
{
    try
    {
        std::cout << "========================================" << std::endl;
        std::cout << "   Modbus RTU Server Demo (over TCP)    " << std::endl;
        std::cout << "========================================" << std::endl;

        /* ── Compile-time register layout ──────────────────
         *  50 holding registers, 30 input registers,
         *  32 coils, 16 discrete inputs
         */
        modbus::CModBusRegisterMap<50, 30, 32, 16> registers;

        /* Pre-populate with sample data */
        registers.write_holding_register(0,  1000);   // e.g. Voltage
        registers.write_holding_register(1,  2500);   // e.g. Current
        registers.write_holding_register(2,  5000);   // e.g. Power
        registers.write_input_register(0,    3300);   // e.g. Temperature
        registers.write_input_register(1,    6500);   // e.g. Humidity
        registers.write_coil(0, true);                // e.g. Relay ON
        registers.set_discrete_input(0, true);        // e.g. Sensor active

        /* Create TCP server transport on port 1502 */
        modbus::TcpServerTransport transport(1502);

        /* Create and run server */
        modbus::protocol::CModBusServer server(transport, registers, 1);
        server.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
