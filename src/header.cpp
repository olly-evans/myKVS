#include "header.h"

Header::Header(uint32_t cs, uint32_t ts, uint8_t v, uint32_t ks, uint32_t vs) {
    checksum = cs;
    timestamp = ts;
    version = v;
    keySize = ks;
    valSize = vs;
    
    recordSize = SIZE + keySize + valSize;
}

std::array<std::byte, Header::SIZE> Header::serialize() const {
    
    std::array<std::byte, SIZE> out{};      

    std::memcpy(out.data() + CHECKSUM_OFFSET,  &checksum,  sizeof(checksum));
    std::memcpy(out.data() + TIMESTAMP_OFFSET, &timestamp, sizeof(timestamp));
    std::memcpy(out.data() + VERSION_OFFSET,   &version,   sizeof(version));
    std::memcpy(out.data() + KEYSIZE_OFFSET,   &keySize,   sizeof(keySize));
    std::memcpy(out.data() + VALUESIZE_OFFSET, &valSize,   sizeof(valSize));

    return out;
}

size_t Header::getRecordSize() const {
    return recordSize;
}

uint32_t Header::getChecksum() const {
    return checksum;
}

void Header::setChecksum(uint32_t cs) {
    checksum = cs;
}

void Header::setTimestamp(uint32_t ts) {
    timestamp = ts;
}

uint32_t Header::getTimestampNow() {

    namespace ch = std::chrono;

    const auto p1 = ch::system_clock::now();
    uint32_t ts = ch::duration_cast<ch::seconds>(p1.time_since_epoch()).count();

    return ts;
}

uint32_t Header::getTimestamp() const {
    return timestamp;
}

uint32_t Header::getKeySize() const {
    return keySize;
}

uint32_t Header::getValueSize() const {
    return valSize;
}
