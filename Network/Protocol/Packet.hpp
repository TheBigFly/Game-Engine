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
        PacketType type = PacketType::PKT_ERROR_INVALID;
        uint16_t payloadSize = 0;
        uint32_t sequence = 0;
        uint32_t timestamp = 0;
        uint32_t clientId = 0;
    };
    #pragma pack(pop)

    class Packet {
    public:
        Packet() = default;
        explicit Packet(PacketType type);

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

        std::vector<uint8_t> serialize() const;
        static Packet deserialize(const std::vector<uint8_t>& buffer);

        PacketType getType() const;
        uint32_t getSequence() const;
        uint32_t getTimestamp() const;
        uint32_t getClientId() const;
        uint16_t getPayloadSize() const;
        const PacketHeader& getHeader() const;

        void setSequence(uint32_t seq);
        void setTimestamp(uint32_t ts);
        void setClientId(uint32_t id);

        void resetRead();
        size_t bytesRemaining() const;
        bool empty() const;
        void clear();

    private:
        PacketHeader _header;
        std::vector<uint8_t> _payload;
        size_t _readPos = 0;
    };
}

#endif