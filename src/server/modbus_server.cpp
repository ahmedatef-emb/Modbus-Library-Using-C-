#include "modbus/modbus_server.hpp"
#include "modbus/modbus_frame.hpp"
#include "modbus/modbus_exception.hpp"
#include <iostream>

namespace modbus::protocol
{

CModBusServer::CModBusServer(ITransport& transport,
                             IRegisterMap& register_map,
                             uint8_t slave_address)
    : m_register_map(register_map),
      m_function_handler(register_map),
      m_transport(transport),
      m_slave_address(slave_address)
{}

void CModBusServer::run()
{
    m_running = true;
    std::cout << "[Server] Running at address " << (int)m_slave_address
              << " ..." << std::endl;

    while (m_running)
    {
        try
        {
            /* Step 1 – receive raw bytes */
            auto request_bytes = m_transport.receive();
            if (request_bytes.empty())
                continue;

            /* Step 2 – parse frame */
            auto request_frame = CModBusFrame::from_bytes(request_bytes);

            /* Step 3 – address filtering */
            if (request_frame.m_address != m_slave_address &&
                request_frame.m_address != BROADCAST_ADDRESS)
                continue;                       // not for us

            /* Step 4 – process request */
            auto response_frame =
                m_function_handler.process_request(request_frame);

            /* Step 5 – don't respond to broadcasts */
            if (request_frame.m_address == BROADCAST_ADDRESS)
                continue;

            /* Step 6 – send response */
            m_transport.send(response_frame.to_bytes());
        }
        catch (const std::exception& e)
        {
            std::cerr << "[Server] Error: " << e.what() << std::endl;
            // Continue running – don't crash on bad frames
        }
    }

    std::cout << "[Server] Stopped." << std::endl;
}

void CModBusServer::stop()
{
    m_running = false;
}

} // namespace modbus::protocol