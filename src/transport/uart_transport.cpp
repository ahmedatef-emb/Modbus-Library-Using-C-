#include "modbus/uart_transport.hpp"
#include <stdexcept>
#include <iostream>
#include <cstring>

#ifdef _WIN32
/* ═══════════════════════════════════════════════════════════════════
 *  Windows implementation – Win32 serial API
 * ═══════════════════════════════════════════════════════════════════ */

namespace modbus
{

UartTransport::UartTransport(const std::string& port_name, int baud_rate)
{
    // Windows COM port path needs the \\.\  prefix for COM >= 10
    std::string path = "\\\\.\\" + port_name;

    m_handle = CreateFileA(
        path.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,                              // exclusive access
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr);

    if (m_handle == INVALID_HANDLE_VALUE)
        throw std::runtime_error("Failed to open serial port: " + port_name);

    /* Configure serial parameters */
    DCB dcb{};
    dcb.DCBlength = sizeof(dcb);
    if (!GetCommState(m_handle, &dcb))
        throw std::runtime_error("GetCommState failed");

    dcb.BaudRate = static_cast<DWORD>(baud_rate);
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity   = NOPARITY;
    dcb.fBinary  = TRUE;
    dcb.fParity  = FALSE;

    if (!SetCommState(m_handle, &dcb))
        throw std::runtime_error("SetCommState failed");

    /* Timeouts: inter-character timeout of 50 ms to detect frame end */
    COMMTIMEOUTS timeouts{};
    timeouts.ReadIntervalTimeout         = 50;
    timeouts.ReadTotalTimeoutMultiplier  = 10;
    timeouts.ReadTotalTimeoutConstant    = 500;   // max wait for first byte
    timeouts.WriteTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant   = 500;
    SetCommTimeouts(m_handle, &timeouts);

    std::cout << "[UART] Opened " << port_name << " @ "
              << baud_rate << " baud" << std::endl;
}

UartTransport::~UartTransport()
{
    if (m_handle != INVALID_HANDLE_VALUE)
        CloseHandle(m_handle);
}

std::vector<uint8_t> UartTransport::receive()
{
    uint8_t buffer[256];
    DWORD   bytes_read = 0;

    if (!ReadFile(m_handle, buffer, sizeof(buffer), &bytes_read, nullptr))
        return {};

    if (bytes_read == 0)
        return {};

    return {buffer, buffer + bytes_read};
}

void UartTransport::send(const std::vector<uint8_t>& data)
{
    DWORD bytes_written = 0;
    WriteFile(m_handle, data.data(),
              static_cast<DWORD>(data.size()),
              &bytes_written, nullptr);
}

} // namespace modbus

#else
/* ═══════════════════════════════════════════════════════════════════
 *  Linux / POSIX implementation
 * ═══════════════════════════════════════════════════════════════════ */
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>

namespace modbus
{

static speed_t baud_to_speed(int baud)
{
    switch (baud)
    {
    case 1200:   return B1200;
    case 2400:   return B2400;
    case 4800:   return B4800;
    case 9600:   return B9600;
    case 19200:  return B19200;
    case 38400:  return B38400;
    case 57600:  return B57600;
    case 115200: return B115200;
    default:     return B9600;
    }
}

UartTransport::UartTransport(const std::string& port_name, int baud_rate)
{
    m_fd = open(port_name.c_str(), O_RDWR | O_NOCTTY);
    if (m_fd < 0)
        throw std::runtime_error("Failed to open serial port: " + port_name);

    struct termios tty{};
    if (tcgetattr(m_fd, &tty) != 0)
        throw std::runtime_error("tcgetattr failed");

    speed_t spd = baud_to_speed(baud_rate);
    cfsetispeed(&tty, spd);
    cfsetospeed(&tty, spd);

    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;   // 8-bit
    tty.c_cflag &= ~(PARENB | PARODD | CSTOPB);   // no parity, 1 stop
    tty.c_cflag |= CLOCAL | CREAD;

    tty.c_iflag &= ~(IXON | IXOFF | IXANY | IGNBRK);
    tty.c_lflag  = 0;                              // raw mode
    tty.c_oflag  = 0;

    /* VMIN=0 VTIME=5 → return after 0.5 s silence (inter-frame detect) */
    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 5;

    tcsetattr(m_fd, TCSANOW, &tty);

    std::cout << "[UART] Opened " << port_name << " @ "
              << baud_rate << " baud" << std::endl;
}

UartTransport::~UartTransport()
{
    if (m_fd >= 0) close(m_fd);
}

std::vector<uint8_t> UartTransport::receive()
{
    uint8_t buffer[256];
    ssize_t n = read(m_fd, buffer, sizeof(buffer));

    if (n <= 0) return {};
    return {buffer, buffer + n};
}

void UartTransport::send(const std::vector<uint8_t>& data)
{
    write(m_fd, data.data(), data.size());
}

} // namespace modbus
#endif
