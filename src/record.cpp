#include "record.h"

/* Each object is responsible for its own serialization and de-serialization. */

Record::Record(std::string k, std::string v) :
    key(std::move(k)),
    value(std::move(v)) {
    
    uint32_t keySize = static_cast<uint32_t>(key.size());
    uint32_t valSize = static_cast<uint32_t>(value.size());

    header = Header(Header::CHECKSUM_PLACEHOLDER, Header::getTimestampNow(), Versions::CURRENT_DATA_FILE_VERSION, keySize, valSize);
}

std::vector<std::byte> Record::serialize() {

    std::vector<std::byte> buf(getRecordSize());
    std::span<std::byte> out(buf); // View over range.

    header.serialize(out.first(Header::SIZE));
    
    std::ranges::copy(std::as_bytes(std::span{key}),   out.begin() + KEY_OFFSET);

    // std::memcpy(buf.data() + KEY_OFFSET,   key.data(),   getKeySize());
    // std::memcpy(buf.data() + VALUE_OFFSET, value.data(), getValueSize());

    // compute the crc excluding crc itself.
    // REASON MOVED TS ABOVE VERSION IN VERSION 0 IS TO SKIP OVER IT IN CHECKSUM.
    // uint32_t crc = getComputedChecksum(buf.data() + header.VERSION_OFFSET, 
    //                                    getRecordSize() - header.CHECKSUM_SIZE); 
    // header.setChecksum(crc);

    // std::memcpy(buf.data(), &crc, header.CHECKSUM_SIZE);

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

uint32_t Record::getComputedChecksum(const char* buf, const size_t size) const {
    boost::crc_32_type result;
    result.process_bytes(buf, size);
    return static_cast<uint32_t>(result.checksum());   
}

uint32_t Record::getChecksum() const {
    return header.getChecksum();
}

uint32_t Record::getTimestamp() const {
    return header.getTimestamp();
}

size_t Record::getRecordSize() const {
    return header.getRecordSize();
}

uint32_t Record::getKeySize() const {
    return header.getKeySize();
}

uint32_t Record::getValueSize() const {
    return header.getValueSize();
}

std::string Record::getKey() const {
    return key;
}

std::string Record::getValue() const {
    return value;
}