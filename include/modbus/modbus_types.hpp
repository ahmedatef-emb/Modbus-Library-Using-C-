#pragma once

#include <cstdint>

namespace modbus
{
    // Type aliases
    using RegisterAddress = uint16_t;
    using RegisterValue   = uint16_t;
    using RegisterCount   = uint16_t;

    // ── Modbus Function Codes ───────────────────────────────────
    namespace function_code
    {
        constexpr uint8_t READ_COILS                = 0x01;
        constexpr uint8_t READ_DISCRETE_INPUTS      = 0x02;
        constexpr uint8_t READ_HOLDING_REGISTERS    = 0x03;
        constexpr uint8_t READ_INPUT_REGISTERS      = 0x04;
        constexpr uint8_t WRITE_SINGLE_COIL         = 0x05;
        constexpr uint8_t WRITE_SINGLE_REGISTER     = 0x06;
        constexpr uint8_t WRITE_MULTIPLE_COILS      = 0x0F;
        constexpr uint8_t WRITE_MULTIPLE_REGISTERS  = 0x10;
    }

    // ── Modbus Exception Codes ──────────────────────────────────
    namespace exception_code
    {
        constexpr uint8_t ILLEGAL_FUNCTION      = 0x01;
        constexpr uint8_t ILLEGAL_DATA_ADDRESS  = 0x02;
        constexpr uint8_t ILLEGAL_DATA_VALUE    = 0x03;
        constexpr uint8_t SERVER_DEVICE_FAILURE  = 0x04;
    }

    constexpr uint8_t EXCEPTION_FLAG     = 0x80;
    constexpr uint8_t BROADCAST_ADDRESS  = 0x00;
    constexpr uint16_t COIL_ON           = 0xFF00;
    constexpr uint16_t COIL_OFF          = 0x0000;
}
