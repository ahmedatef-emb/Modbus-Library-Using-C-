#pragma once

#include <array>
#include <cstdint>
#include <cstddef>
#include "modbus/modbus_exception.hpp"
#include "modbus/modbus_types.hpp"

namespace modbus
{
    /**
     * @brief Abstract interface for the Modbus data model.
     *
     * Four primary tables per the Modbus specification:
     *   - Coils            (read/write, 1-bit)   FC 0x01, 0x05, 0x0F
     *   - Discrete Inputs  (read-only,  1-bit)   FC 0x02
     *   - Input Registers  (read-only,  16-bit)  FC 0x04
     *   - Holding Registers(read/write, 16-bit)  FC 0x03, 0x06, 0x10
     */
    class IRegisterMap
    {
    public:
        virtual ~IRegisterMap() = default;

        virtual bool     read_coil(uint16_t address) const = 0;
        virtual void     write_coil(uint16_t address, bool value) = 0;
        virtual size_t   coil_count() const = 0;

        virtual bool     read_discrete_input(uint16_t address) const = 0;
        virtual size_t   discrete_input_count() const = 0;

        virtual uint16_t read_input_register(uint16_t address) const = 0;
        virtual void     write_input_register(uint16_t address, uint16_t value) = 0;
        virtual size_t   input_register_count() const = 0;

        virtual uint16_t read_holding_register(uint16_t address) const = 0;
        virtual void     write_holding_register(uint16_t address, uint16_t value) = 0;
        virtual size_t   holding_register_count() const = 0;
    };

    /**
     * @brief Compile-time configurable register map.
     *
     * Template parameters let the user define the exact size of each
     * register table at compile time, tailoring memory to the device.
     *
     * @code
     *   // 50 holding, 20 input, 32 coils, 16 discrete inputs
     *   modbus::CModBusRegisterMap<50, 20, 32, 16>  registers;
     * @endcode
     */
    template<
        size_t HoldingRegCount    = 100,
        size_t InputRegCount      = 100,
        size_t CoilCount          = 100,
        size_t DiscreteInputCount = 100
    >
    class CModBusRegisterMap : public IRegisterMap
    {
    public:
        CModBusRegisterMap()
        {
            m_holding_registers.fill(0);
            m_input_registers.fill(0);
            m_coils.fill(false);
            m_discrete_inputs.fill(false);
        }

        // ── Coils ─────────────────────────────────────────
        bool read_coil(uint16_t address) const override
        {
            validate(address, CoilCount, "Coil");
            return m_coils[address];
        }
        void write_coil(uint16_t address, bool value) override
        {
            validate(address, CoilCount, "Coil");
            m_coils[address] = value;
        }
        size_t coil_count() const override { return CoilCount; }

        // ── Discrete Inputs ───────────────────────────────
        bool read_discrete_input(uint16_t address) const override
        {
            validate(address, DiscreteInputCount, "Discrete Input");
            return m_discrete_inputs[address];
        }
        /** Server-side helper to set discrete input values. */
        void set_discrete_input(uint16_t address, bool value)
        {
            validate(address, DiscreteInputCount, "Discrete Input");
            m_discrete_inputs[address] = value;
        }
        size_t discrete_input_count() const override { return DiscreteInputCount; }

        // ── Input Registers ───────────────────────────────
        uint16_t read_input_register(uint16_t address) const override
        {
            validate(address, InputRegCount, "Input Register");
            return m_input_registers[address];
        }
        void write_input_register(uint16_t address, uint16_t value) override
        {
            validate(address, InputRegCount, "Input Register");
            m_input_registers[address] = value;
        }
        size_t input_register_count() const override { return InputRegCount; }

        // ── Holding Registers ─────────────────────────────
        uint16_t read_holding_register(uint16_t address) const override
        {
            validate(address, HoldingRegCount, "Holding Register");
            return m_holding_registers[address];
        }
        void write_holding_register(uint16_t address, uint16_t value) override
        {
            validate(address, HoldingRegCount, "Holding Register");
            m_holding_registers[address] = value;
        }
        size_t holding_register_count() const override { return HoldingRegCount; }

    private:
        std::array<uint16_t, HoldingRegCount>    m_holding_registers;
        std::array<uint16_t, InputRegCount>      m_input_registers;
        std::array<bool,     CoilCount>          m_coils;
        std::array<bool,     DiscreteInputCount> m_discrete_inputs;

        static void validate(uint16_t address, size_t max, const char* name)
        {
            if (address >= max)
                throw ModbusException(exception_code::ILLEGAL_DATA_ADDRESS,
                                      std::string(name) + " address out of range");
        }
    };
}