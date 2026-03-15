#pragma once

#include <vector>
#include <cstdint>




namespace modbus::protocol
{
    class ITransport
    {
        public:
            virtual ~ITransport() = default;
            /*Receive Raw Bytes from transport layer*/
            virtual std::vector<uint8_t> receive() = 0 ; 

            /*Send Raw Bytes to transport layer*/
            virtual void send(const std::vector<uint8_t>& data) = 0;
    };



}