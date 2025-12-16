#ifndef PACKET_TYPE_HPP
#define PACKET_TYPE_HPP

#include <cstdint>

#ifdef ERROR_TIMEOUT
#undef ERROR_TIMEOUT
#endif

namespace network {
    enum class PacketType : uint8_t {
        LOBBY_CONNECT       = 0x01,
        LOBBY_LIST          = 0x02,
        LOBBY_CREATE        = 0x03,
        LOBBY_JOIN          = 0x04,
        LOBBY_GAME_START    = 0x05,
        LOBBY_GAME_END      = 0x06,
        LOBBY_LAUNCH        = 0x07,
        LOBBY_LEAVE         = 0x08,

        CONNECT         = 0x09,
        CONNECT_ACK     = 0x0A,
        DISCONNECT      = 0x0B,
        PING            = 0x0C,
        PONG            = 0x0D,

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

        ERR_INVALID   = 0xF0,
        ERR_FULL      = 0xF1,
        ERR_TIMEOUT   = 0xF2
    };
}

#endif