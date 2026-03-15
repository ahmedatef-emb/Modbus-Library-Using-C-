#include "modbus/tcp_transport.hpp"
#include <iostream>
#include <stdexcept>

namespace modbus
{

/* ── Platform helpers ──────────────────────────────────────────── */

void platform_socket_init()
{
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
        throw std::runtime_error("WSAStartup failed");
#endif
}

void platform_socket_cleanup()
{
#ifdef _WIN32
    WSACleanup();
#endif
}

void platform_close_socket(socket_t sock)
{
    if (sock == INVALID_SOCK) return;
#ifdef _WIN32
    closesocket(sock);
#else
    close(sock);
#endif
}

/* ── TcpServerTransport ────────────────────────────────────────── */

TcpServerTransport::TcpServerTransport(int port)
{
    platform_socket_init();

    m_listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_listen_socket == INVALID_SOCK)
        throw std::runtime_error("Failed to create server socket");

    // Allow port reuse
    int opt = 1;
#ifdef _WIN32
    setsockopt(m_listen_socket, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&opt), sizeof(opt));
#else
    setsockopt(m_listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(static_cast<uint16_t>(port));
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(m_listen_socket, reinterpret_cast<sockaddr*>(&addr),
             sizeof(addr)) != 0)
        throw std::runtime_error("bind() failed");

    if (listen(m_listen_socket, 1) != 0)
        throw std::runtime_error("listen() failed");

    std::cout << "[TCP Server] Listening on port " << port
              << " – waiting for client..." << std::endl;

    m_client_socket = accept(m_listen_socket, nullptr, nullptr);
    if (m_client_socket == INVALID_SOCK)
        throw std::runtime_error("accept() failed");

    std::cout << "[TCP Server] Client connected." << std::endl;
}

TcpServerTransport::~TcpServerTransport()
{
    platform_close_socket(m_client_socket);
    platform_close_socket(m_listen_socket);
    platform_socket_cleanup();
}

std::vector<uint8_t> TcpServerTransport::receive()
{
    uint8_t buffer[256];
    int bytes = recv(m_client_socket,
                     reinterpret_cast<char*>(buffer), sizeof(buffer), 0);

    if (bytes <= 0)
        return {};                        // connection closed or error

    return {buffer, buffer + bytes};
}

void TcpServerTransport::send(const std::vector<uint8_t>& data)
{
    ::send(m_client_socket,
           reinterpret_cast<const char*>(data.data()),
           static_cast<int>(data.size()), 0);
}

/* ── TcpClientTransport ────────────────────────────────────────── */

TcpClientTransport::TcpClientTransport(const std::string& host, int port)
{
    platform_socket_init();

    m_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_socket == INVALID_SOCK)
        throw std::runtime_error("Failed to create client socket");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(static_cast<uint16_t>(port));

    addr.sin_addr.s_addr = inet_addr(host.c_str());

    if (connect(m_socket, reinterpret_cast<sockaddr*>(&addr),
                sizeof(addr)) != 0)
        throw std::runtime_error("connect() failed to " + host +
                                 ":" + std::to_string(port));

    std::cout << "[TCP Client] Connected to " << host << ":" << port
              << std::endl;
}

TcpClientTransport::~TcpClientTransport()
{
    platform_close_socket(m_socket);
    platform_socket_cleanup();
}

std::vector<uint8_t> TcpClientTransport::receive()
{
    uint8_t buffer[256];
    int bytes = recv(m_socket,
                     reinterpret_cast<char*>(buffer), sizeof(buffer), 0);

    if (bytes <= 0)
        return {};

    return {buffer, buffer + bytes};
}

void TcpClientTransport::send(const std::vector<uint8_t>& data)
{
    ::send(m_socket,
           reinterpret_cast<const char*>(data.data()),
           static_cast<int>(data.size()), 0);
}

} // namespace modbus