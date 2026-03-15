#pragma once

#include "modbus/transport.hpp"
#include <string>
#include <cstdint>

/* ── Platform-specific socket types ─────────────────────────────── */
#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "Ws2_32.lib")
    using socket_t = SOCKET;
    #define INVALID_SOCK INVALID_SOCKET
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    using socket_t = int;
    #define INVALID_SOCK (-1)
#endif

namespace modbus
{
    void platform_socket_init();
    void platform_socket_cleanup();
    void platform_close_socket(socket_t sock);

    /**
     * @brief TCP transport – server side (listens, accepts one client).
     */
    class TcpServerTransport : public protocol::ITransport
    {
    public:
        explicit TcpServerTransport(int port);
        ~TcpServerTransport() override;

        std::vector<uint8_t> receive() override;
        void send(const std::vector<uint8_t>& data) override;

    private:
        socket_t m_listen_socket = INVALID_SOCK;
        socket_t m_client_socket = INVALID_SOCK;
    };

    /**
     * @brief TCP transport – client side (connects to server).
     */
    class TcpClientTransport : public protocol::ITransport
    {
    public:
        TcpClientTransport(const std::string& host, int port);
        ~TcpClientTransport() override;

        std::vector<uint8_t> receive() override;
        void send(const std::vector<uint8_t>& data) override;

    private:
        socket_t m_socket = INVALID_SOCK;
    };
}
