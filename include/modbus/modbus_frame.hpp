#pragma once 

#include <cstdint>
#include <vector>



namespace modbus::protocol
{

    class CModBusFrame
    {
        public:
            uint8_t m_address;
            uint8_t m_function_code;
            std::vector<uint8_t> m_data;

            CModBusFrame() = default ;
            CModBusFrame(uint8_t address, uint8_t function, const std::vector<uint8_t>& data):
                m_address(address),
                m_function_code(function),
                m_data(data){}
            
            std::vector<uint8_t> to_bytes() const;

            static CModBusFrame from_bytes(const std::vector<uint8_t>& raw_frame);

            static bool validate_crc(const std::vector<uint8_t>& raw_frame);



    


    };




}