#ifndef PACKET_HPP
#define PACKET_HPP

#include <cstdint>
#include <vector>
#include <cstring>
#include <stdexcept>
#include <type_traits>
#include "PacketType.hpp"

namespace network {

    constexpr uint32_t PACKET_MAGIC = 0x52545950;
    constexpr size_t PACKET_MAX_SIZE = 1024;

    #pragma pack(push, 1)
    struct PacketHeader {
        uint32_t magic = PACKET_MAGIC;
        PacketType type = PacketType::ERROR_INVALID;
        uint16_t payloadSize = 0;
        uint32_t sequence = 0;
        uint32_t timestamp = 0;
        uint32_t clientId = 0;
    };
    #pragma pack(pop)

    class Packet {
    public:
        Packet() = default;

        explicit Packet(PacketType type) {
            _header.type = type;
        }

        template<typename T>
        Packet& operator<<(const T& data) {
            static_assert(std::is_trivially_copyable_v<T>,
                "Type must be trivially copyable");

            size_t oldSize = _payload.size();
            if (oldSize + sizeof(T) > PACKET_MAX_SIZE - sizeof(PacketHeader)) {
                throw std::runtime_error("Packet payload overflow");
            }

            _payload.resize(oldSize + sizeof(T));
            std::memcpy(_payload.data() + oldSize, &data, sizeof(T));
            _header.payloadSize = static_cast<uint16_t>(_payload.size());
            return *this;
        }

        template<typename T>
        Packet& operator>>(T& data) {
            static_assert(std::is_trivially_copyable_v<T>,
                "Type must be trivially copyable");

            if (_readPos + sizeof(T) > _payload.size()) {
                throw std::runtime_error("Packet read overflow");
            }

            std::memcpy(&data, _payload.data() + _readPos, sizeof(T));
            _readPos += sizeof(T);
            return *this;
        }

        std::vector<uint8_t> serialize() const {
            std::vector<uint8_t> buffer(sizeof(PacketHeader) + _payload.size());
            std::memcpy(buffer.data(), &_header, sizeof(PacketHeader));

            if (!_payload.empty()) {
                std::memcpy(buffer.data() + sizeof(PacketHeader),
                           _payload.data(), _payload.size());
            }
            return buffer;
        }

        static Packet deserialize(const std::vector<uint8_t>& buffer) {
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

        PacketType getType() const { return _header.type; }
        uint32_t getSequence() const { return _header.sequence; }
        uint32_t getTimestamp() const { return _header.timestamp; }
        uint32_t getClientId() const { return _header.clientId; }
        uint16_t getPayloadSize() const { return _header.payloadSize; }
        const PacketHeader& getHeader() const { return _header; }

        void setSequence(uint32_t seq) { _header.sequence = seq; }
        void setTimestamp(uint32_t ts) { _header.timestamp = ts; }
        void setClientId(uint32_t id) { _header.clientId = id; }

        void resetRead() { _readPos = 0; }
        size_t bytesRemaining() const { return _payload.size() - _readPos; }
        bool empty() const { return _payload.empty(); }
        void clear() {
            _payload.clear();
            _readPos = 0;
            _header.payloadSize = 0;
        }

    private:
        PacketHeader _header;
        std::vector<uint8_t> _payload;
        size_t _readPos = 0;
    };
}

#endif