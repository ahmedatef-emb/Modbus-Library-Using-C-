#pragma once

#include <cstdint>
#include <string>
#include <stdexcept>
#include "modbus/modbus_types.hpp"

namespace modbus
{
    /**
     * @brief Represents a Modbus protocol-level exception.
     *
     * When the server encounters a valid request it cannot fulfil,
     * it returns an exception response frame.  This class carries
     * the Modbus exception code so the function handler can build
     * the correct response.
     */
    class ModbusException : public std::runtime_error
    {
    public:
        ModbusException(uint8_t exception_code, const std::string& message)
            : std::runtime_error(message),
              m_exception_code(exception_code) {}

        uint8_t code() const noexcept { return m_exception_code; }

    private:
        uint8_t m_exception_code;
    };
}
