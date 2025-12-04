#include "Packet.hpp"
#include <cstring>
#include <stdexcept>

namespace network {

    Packet::Packet(PacketType type) {
        _header.type = type;
    }

    std::vector<uint8_t> Packet::serialize() const {
        std::vector<uint8_t> buffer(sizeof(PacketHeader) + _payload.size());
        std::memcpy(buffer.data(), &_header, sizeof(PacketHeader));

        if (!_payload.empty()) {
            std::memcpy(buffer.data() + sizeof(PacketHeader),
                        _payload.data(), _payload.size());
        }
        return buffer;
    }

    Packet Packet::deserialize(const std::vector<uint8_t>& buffer) {
        if (buffer.size() < sizeof(PacketHeader)) {
            throw std::runtime_error("Buffer too small for header");
        }

        Packet packet;
        std::memcpy(&packet._header, buffer.data(), sizeof(PacketHeader));

        if (packet._header.magic != PACKET_MAGIC) {
            throw std::runtime_error("Invalid packet magic number");
        }

        size_t expectedSize = sizeof(PacketHeader) + packet._header.payloadSize;
        if (buffer.size() < expectedSize) {
            throw std::runtime_error("Buffer size mismatch");
        }

        if (packet._header.payloadSize > 0) {
            packet._payload.resize(packet._header.payloadSize);
            std::memcpy(packet._payload.data(),
                        buffer.data() + sizeof(PacketHeader),
                        packet._header.payloadSize);
        }

        return packet;
    }

    PacketType Packet::getType() const{ return _header.type; }
    uint32_t Packet::getSequence() const { return _header.sequence; }
    uint32_t Packet::getTimestamp() const { return _header.timestamp; }
    uint32_t Packet::getClientId() const { return _header.clientId; }
    uint16_t Packet::getPayloadSize() const { return _header.payloadSize; }
    const PacketHeader& Packet::getHeader() const { return _header; }

    void Packet::setSequence(uint32_t seq) { _header.sequence = seq; }
    void Packet::setTimestamp(uint32_t ts) { _header.timestamp = ts; }
    void Packet::setClientId(uint32_t id) { _header.clientId = id; }

    void Packet::resetRead() { _readPos = 0; }
    size_t Packet::bytesRemaining() const { return _payload.size() - _readPos; }
    bool Packet::empty() const { return _payload.empty(); }

    void Packet::clear() {
        _payload.clear();
        _readPos = 0;
        _header.payloadSize = 0;
    }
}