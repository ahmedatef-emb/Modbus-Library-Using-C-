#pragma once

#include "modbus/modbus_frame.hpp"
#include "modbus/transport.hpp"
#include <vector>
#include <cstdint>

namespace modbus
{
    /**
     * @brief Modbus RTU Client (Master).
     *
     * Provides high-level APIs for every standard Modbus operation.
     * Handles frame construction, endianness, CRC, and exception detection.
     */
    class CModBusClient
    {
    public:
        /**
         * @param transport       Transport layer to use.
         * @param server_address  Target slave address (1-247).
         */
        CModBusClient(protocol::ITransport& transport, uint8_t server_address = 1);

        // ── Coil Operations ──────────────────────────────
        std::vector<bool>     read_coils(uint16_t address, uint16_t quantity);
        void                  write_single_coil(uint16_t address, bool value);
        void                  write_multiple_coils(uint16_t address,
                                                   const std::vector<bool>& values);

        // ── Discrete Input Operations ────────────────────
        std::vector<bool>     read_discrete_inputs(uint16_t address, uint16_t quantity);

        // ── Register Operations ──────────────────────────
        std::vector<uint16_t> read_holding_registers(uint16_t address, uint16_t quantity);
        std::vector<uint16_t> read_input_registers(uint16_t address, uint16_t quantity);
        void                  write_single_register(uint16_t address, uint16_t value);
        void                  write_multiple_registers(uint16_t address,
                                                       const std::vector<uint16_t>& values);

    private:
        protocol::ITransport& m_transport;
        uint8_t               m_server_address;

        protocol::CModBusFrame send_and_receive(const protocol::CModBusFrame& request);
        void check_exception_response(const protocol::CModBusFrame& response);
    };
}