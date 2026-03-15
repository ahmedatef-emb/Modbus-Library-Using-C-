#pragma once

#include "modbus/transport.hpp"
#include <string>

/* ── Platform-specific serial handle ────────────────────────────── */
#ifdef _WIN32
    #include <windows.h>
#else
    #include <termios.h>
#endif

namespace modbus
{
    /**
     * @brief UART (serial port) transport for Modbus RTU.
     *
     * Platform abstraction:
     *   Windows  – Win32 CreateFile / ReadFile / WriteFile on COMx
     *   Linux    – POSIX open / read / write on /dev/ttyXxx
     *
     * Frame boundaries are detected via inter-character timeout
     * (approximation of the 3.5-character silence in Modbus RTU).
     */
    class UartTransport : public protocol::ITransport
    {
    public:
        /**
         * @param port_name  e.g. "COM3" (Windows) or "/dev/ttyUSB0" (Linux)
         * @param baud_rate  Serial baud rate (default 9600)
         */
        UartTransport(const std::string& port_name, int baud_rate = 9600);
        ~UartTransport() override;

        std::vector<uint8_t> receive() override;
        void send(const std::vector<uint8_t>& data) override;

    private:
#ifdef _WIN32
        HANDLE m_handle = INVALID_HANDLE_VALUE;
#else
        int m_fd = -1;
#endif
    };
}
