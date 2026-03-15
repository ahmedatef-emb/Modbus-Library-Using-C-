/**
 * @file  modbus_client_app.cpp
 * @brief Demo Modbus RTU Client over TCP.
 *
 * Demonstrates every client API:
 *   - Read/Write Holding Registers
 *   - Read Input Registers
 *   - Read/Write Coils
 *   - Read Discrete Inputs
 *   - Write Multiple Registers / Coils
 *   - Exception handling
 *
 * Usage:  First start modbus_server.exe, then run modbus_client.exe
 */

#include <iostream>
#include <iomanip>
#include "modbus/modbus_client.hpp"
#include "modbus/modbus_exception.hpp"
#include "modbus/tcp_transport.hpp"

static void print_registers(const std::string& label,
                             const std::vector<uint16_t>& vals)
{
    std::cout << label;
    for (auto v : vals) std::cout << " " << v;
    std::cout << std::endl;
}

static void print_bits(const std::string& label,
                        const std::vector<bool>& vals)
{
    std::cout << label;
    for (auto v : vals) std::cout << " " << (v ? "ON" : "OFF");
    std::cout << std::endl;
}

int main()
{
    try
    {
        std::cout << "========================================" << std::endl;
        std::cout << "   Modbus RTU Client Demo (over TCP)    " << std::endl;
        std::cout << "========================================" << std::endl;

        modbus::TcpClientTransport transport("127.0.0.1", 1502);
        modbus::CModBusClient client(transport, 1);

        /* ── FC 0x03: Read Holding Registers ───────────── */
        std::cout << "\n--- Read Holding Registers (0-2) ---" << std::endl;
        auto holdings = client.read_holding_registers(0, 3);
        print_registers("  Values:", holdings);

        /* ── FC 0x04: Read Input Registers ─────────────── */
        std::cout << "\n--- Read Input Registers (0-1) ---" << std::endl;
        auto inputs = client.read_input_registers(0, 2);
        print_registers("  Values:", inputs);

        /* ── FC 0x01: Read Coils ───────────────────────── */
        std::cout << "\n--- Read Coils (0-3) ---" << std::endl;
        auto coils = client.read_coils(0, 4);
        print_bits("  Coils:", coils);

        /* ── FC 0x02: Read Discrete Inputs ─────────────── */
        std::cout << "\n--- Read Discrete Inputs (0-3) ---" << std::endl;
        auto di = client.read_discrete_inputs(0, 4);
        print_bits("  Inputs:", di);

        /* ── FC 0x06: Write Single Register ────────────── */
        std::cout << "\n--- Write Single Register [3] = 9999 ---" << std::endl;
        client.write_single_register(3, 9999);
        auto check1 = client.read_holding_registers(3, 1);
        print_registers("  Readback:", check1);

        /* ── FC 0x05: Write Single Coil ────────────────── */
        std::cout << "\n--- Write Single Coil [1] = ON ---" << std::endl;
        client.write_single_coil(1, true);
        auto check2 = client.read_coils(0, 4);
        print_bits("  Coils:", check2);

        /* ── FC 0x10: Write Multiple Registers ─────────── */
        std::cout << "\n--- Write Multiple Registers [10..12] = {100,200,300} ---"
                  << std::endl;
        client.write_multiple_registers(10, {100, 200, 300});
        auto check3 = client.read_holding_registers(10, 3);
        print_registers("  Readback:", check3);

        /* ── FC 0x0F: Write Multiple Coils ─────────────── */
        std::cout << "\n--- Write Multiple Coils [4..7] = {ON,OFF,ON,OFF} ---"
                  << std::endl;
        client.write_multiple_coils(4, {true, false, true, false});
        auto check4 = client.read_coils(0, 8);
        print_bits("  Coils:", check4);

        /* ── Exception handling demo ───────────────────── */
        std::cout << "\n--- Exception test: read out-of-range register ---"
                  << std::endl;
        try
        {
            client.read_holding_registers(999, 1);
        }
        catch (const modbus::ModbusException& e)
        {
            std::cout << "  Caught expected exception: " << e.what()
                      << " (code 0x" << std::hex << (int)e.code()
                      << std::dec << ")" << std::endl;
        }

        std::cout << "\n========================================" << std::endl;
        std::cout << "   All demos completed successfully!     " << std::endl;
        std::cout << "========================================" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
