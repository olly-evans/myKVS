#include "record.h"

/* Each object is responsible for its own serialization and de-serialization. */

Record::Record(std::string key, std::string value) : mKey(std::move(key)), mValue(std::move(value)) {
    
    uint32_t keySize = static_cast<uint32_t>(mKey.size());
    uint32_t valSize = static_cast<uint32_t>(mValue.size());

    mHeader = Header(Header::CHECKSUM_PLACEHOLDER, 
                    Header::getTimestampNow(), 
                    Versions::CURRENT_DATA_FILE_VERSION, 
                    keySize, 
                    valSize);
}

std::vector<std::byte> Record::serialize() {

    std::vector<std::byte> buf(getRecordSize());
    std::span<std::byte> out(buf); // View over range.

    const auto hdr = mHeader.serialize();
    std::ranges::copy(hdr, out.begin());
    
    std::ranges::copy(std::as_bytes(std::span{mKey}),   out.begin() + KEY_OFFSET);
    std::ranges::copy(std::as_bytes(std::span{mValue}), out.begin() + VALUE_OFFSET);

    // Computing checksum from version onwards. Excludes checksum and timestamp.
    uint32_t crc = getComputedChecksum(out.subspan(Header::VERSION_OFFSET)); 
    mHeader.setChecksum(crc);

    std::ranges::copy(std::as_bytes(std::span{&crc, 1}), out.begin());

    return buf;
}

// Record Record::deserialize(std::ifstream& in, const uint64_t recFileOffset) {

//     if (recFileOffset > 0)
//         in.seekg(static_cast<std::streamoff>(recFileOffset), std::ios_base::beg);

//     uint32_t crc       = readField<uint32_t>(in);
//     uint64_t timestamp = readField<uint64_t>(in);
//     uint32_t keySize   = readField<uint32_t>(in);
//     uint32_t valSize   = readField<uint32_t>(in);
//     std::string key    = readString(in, keySize);
//     std::string val    = readString(in, valSize);

//     Record rec(key, val);

//     if (rec.verifyChecksum(crc))
//         throw std::runtime_error("Read CRC and expected CRC not equal.");
        
//     return rec;
// }

bool Record::verifyChecksum(uint32_t checksum) {
    serialize();
    return checksum == getChecksum();
}

uint32_t Record::getComputedChecksum(std::span<const std::byte> buf) const {
    boost::crc_32_type result;
    result.process_bytes(buf.data(), buf.size_bytes());
    return static_cast<uint32_t>(result.checksum());   
}

uint32_t Record::getChecksum() const {
    return mHeader.getChecksum();
}

uint32_t Record::getTimestamp() const {
    return mHeader.getTimestamp();
}

size_t Record::getRecordSize() const {
    return mHeader.getRecordSize();
}

uint32_t Record::getKeySize() const {
    return mHeader.getKeySize();
}

uint32_t Record::getValueSize() const {
    return mHeader.getValueSize();
}

std::string Record::getKey() const {
    return mKey;
}

std::string Record::getValue() const {
    return mValue;
}