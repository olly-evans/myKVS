#pragma once

#include <string>
#include <cstdint>
#include <chrono>
#include <boost/crc.hpp>
#include <vector>

class Header {

    public:
        Header() = default;
        ~Header() = default;

        Header(uint32_t tStamp, uint8_t ver, uint32_t kSize, uint32_t vSize);
        
        void serialize(std::vector<char>& buf) const;
        static Header deserialize(std::vector<char> buf);

        [[nodiscard]] size_t getRecordSize() const;

        [[nodiscard]] uint32_t getChecksum() const;
        [[nodiscard]] unsigned int getComputedChecksum() const;
        void setChecksum(uint32_t checksum);


        [[nodiscard]] static uint32_t getTimestampNow();
        [[nodiscard]] uint32_t getTimestamp() const;
        void setTimestamp(uint32_t ts);

        [[nodiscard]] uint32_t getKeySize() const;
        [[nodiscard]] uint32_t getValueSize() const;

    private:

        /* Memory-aligned - see versions.h for datafile write order. */

        size_t recordSize;
        
        uint32_t checksum; 
        uint32_t timestamp;

        uint32_t keySize; 
        uint32_t valSize;

        uint8_t version;
        
    public:

        static constexpr size_t CHECKSUM_SIZE  = sizeof(checksum);
        static constexpr size_t TIMESTAMP_SIZE = sizeof(timestamp);
        static constexpr size_t VERSION_SIZE   = sizeof(version);
        static constexpr size_t KEYSIZE_SIZE   = sizeof(keySize);
        static constexpr size_t VALUESIZE_SIZE = sizeof(valSize);

        static constexpr size_t HEADER_SIZE = CHECKSUM_SIZE + TIMESTAMP_SIZE +
                                            VERSION_SIZE  + KEYSIZE_SIZE  + 
                                            VALUESIZE_SIZE;

        static constexpr size_t CHECKSUM_OFFSET = 0;
        static constexpr size_t TIMESTAMP_OFFSET = CHECKSUM_OFFSET + CHECKSUM_SIZE;
        static constexpr size_t VERSION_OFFSET = TIMESTAMP_OFFSET + TIMESTAMP_SIZE;
        static constexpr size_t KEYSIZE_OFFSET = VERSION_OFFSET + VERSION_SIZE;
        static constexpr size_t VALUESIZE_OFFSET = KEYSIZE_OFFSET + KEYSIZE_SIZE;

        // const size_t KEY_OFFSET = VALUESIZE_OFFSET + VALUESIZE_SIZE;
        // const size_t VALUE_OFFSET = KEY_OFFSET + getKeySize();
};