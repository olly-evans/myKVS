#pragma once

#include <cstdint>

/* 
    CURRENT_DATA_FILE_VERSION 0
    
    crc (Computed checksum)
    timestamp (Timestamp at record instantiation)
    version (Version of record write order)
    key-size (bytes)
    value-size (bytes)
    key
    value
    
*/

namespace Versions {
    inline constexpr uint8_t CURRENT_DATA_FILE_VERSION = 0;
    inline constexpr uint8_t CURRENT_INDEX_FILE_VERSION = 0;
    inline constexpr uint8_t CURRENT_TOMBSTONE_FILE_VERSION = 0;
    inline constexpr uint8_t CURRENT_META_FILE_VERSION = 0;
}