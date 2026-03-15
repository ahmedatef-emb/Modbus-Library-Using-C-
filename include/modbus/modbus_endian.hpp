#pragma once

#include <cstdint>
#include <vector>

namespace modbus::utils
{
    /** Encode a uint16_t into big-endian (Modbus network order). */
    inline void encode_uint16_be(std::vector<uint8_t>& buffer, uint16_t value)
    {
        buffer.push_back(static_cast<uint8_t>(value >> 8));
        buffer.push_back(static_cast<uint8_t>(value & 0xFF));
    }

    /** Decode a uint16_t from big-endian bytes at offset. */
    inline uint16_t decode_uint16_be(const std::vector<uint8_t>& data, size_t offset)
    {
        return static_cast<uint16_t>((data[offset] << 8) | data[offset + 1]);
    }

    /** Decode a uint16_t from two individual big-endian bytes. */
    inline uint16_t decode_uint16_be(uint8_t high, uint8_t low)
    {
        return static_cast<uint16_t>((high << 8) | low);
    }
}
