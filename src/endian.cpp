
#include "endian.h"

namespace Endian {

    // Compile time checks.

    constexpr uint16_t htole16(uint16_t host16Bits) {
        if constexpr (std::endian::native == std::endian::little) return host16Bits;
        else return std::byteswap(host16Bits);
    }

    constexpr uint32_t htole32(uint32_t host32Bits) {
        if constexpr (std::endian::native == std::endian::little) return host32Bits;
        else return std::byteswap(host32Bits);
    }

    constexpr uint64_t htole64(uint64_t host64Bits) {
        if constexpr (std::endian::native == std::endian::little) return host64Bits;
        else return std::byteswap(host64Bits);
    }
}