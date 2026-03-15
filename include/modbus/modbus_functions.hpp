#pragma once

#include "modbus/modbus_frame.hpp"
#include "modbus/modbus_register_map.hpp"

namespace modbus::protocol
{
    /**
     * @brief Processes Modbus requests and dispatches to handlers.
     *
     * Supports all 8 standard function codes (0x01-0x06, 0x0F, 0x10).
     * Returns proper Modbus exception response frames on errors.
     */
    class ModbusFunctionHandler
    {
    public:
        explicit ModbusFunctionHandler(IRegisterMap& map);

        /** Process a request and return the response (never throws to caller). */
        CModBusFrame process_request(const CModBusFrame& request);

    private:
        IRegisterMap& m_register_map;

        CModBusFrame handle_read_coils(const CModBusFrame& req);
        CModBusFrame handle_read_discrete_inputs(const CModBusFrame& req);
        CModBusFrame handle_read_holding_registers(const CModBusFrame& req);
        CModBusFrame handle_read_input_registers(const CModBusFrame& req);
        CModBusFrame handle_write_single_coil(const CModBusFrame& req);
        CModBusFrame handle_write_single_register(const CModBusFrame& req);
        CModBusFrame handle_write_multiple_coils(const CModBusFrame& req);
        CModBusFrame handle_write_multiple_registers(const CModBusFrame& req);

        static CModBusFrame make_exception_response(
            uint8_t address, uint8_t function_code, uint8_t exception_code);
    };
}
