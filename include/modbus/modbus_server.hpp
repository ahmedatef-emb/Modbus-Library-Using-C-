#pragma once

#include "modbus/modbus_register_map.hpp"
#include "modbus/modbus_functions.hpp"
#include "modbus/transport.hpp"
#include <cstdint>
#include <atomic>

namespace modbus::protocol
{
    /**
     * @brief Modbus RTU Server (Slave).
     *
     * Exception-safe: protocol errors produce exception response
     * frames rather than crashing the server.
     */
    class CModBusServer
    {
    public:
        /**
         * @param transport      Transport layer reference.
         * @param register_map   Register data model reference.
         * @param slave_address  This server's Modbus address (1-247).
         */
        CModBusServer(ITransport& transport,
                      IRegisterMap& register_map,
                      uint8_t slave_address = 1);

        /** Start the server loop (blocks until stop() is called). */
        void run();

        /** Signal the server to stop gracefully. */
        void stop();

    private:
        IRegisterMap&         m_register_map;
        ModbusFunctionHandler m_function_handler;
        ITransport&           m_transport;
        uint8_t               m_slave_address;
        std::atomic<bool>     m_running{false};
    };
}