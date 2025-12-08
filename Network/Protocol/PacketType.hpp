#ifndef PACKET_TYPE_HPP
#define PACKET_TYPE_HPP

#include <cstdint>

namespace network {
    enum class PacketType : uint8_t {
        CONNECT         = 0x01,
        CONNECT_ACK     = 0x02,
        DISCONNECT      = 0x03,
        PING            = 0x04,
        PONG            = 0x05,

        PLAYER_INPUT    = 0x10,
        PLAYER_POSITION = 0x11,
        PLAYER_SHOOT    = 0x12,
        PLAYER_DEATH    = 0x13,
        PLAYER_RESPAWN  = 0x14,

        ENTITY_SPAWN    = 0x20,
        ENTITY_DESTROY  = 0x21,
        ENTITY_POSITION = 0x22,
        ENTITY_HEALTH   = 0x23,

        GAME_START      = 0x30,
        GAME_END        = 0x31,
        GAME_PAUSE      = 0x32,
        SCORE_UPDATE    = 0x33,
        LEVEL_CHANGE    = 0x34,

        ERROR_INVALID   = 0xF0,
        ERROR_FULL      = 0xF1,
        ERROR_TIMEOUT   = 0xF2
    };
}

#endif