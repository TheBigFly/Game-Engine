#ifndef PAYLOAD_TYPES_HPP
#define PAYLOAD_TYPES_HPP

#include <cstdint>
#include <cstring>

namespace network::payload {

    #pragma pack(push, 1)

    struct Connect {
        char playerName[32] = {0};

        Connect() = default;
        explicit Connect(const char* name) {
            strncpy(playerName, name, 31);
            playerName[31] = '\0';
        }
    };

    struct ConnectAck {
        uint32_t clientId = 0;
        uint32_t tickRate = 60;
    };

    struct Disconnect {
        uint32_t clientId = 0;
        uint8_t reason = 0;
    };

    struct PlayerInput {
        uint32_t playerId = 0;
        int8_t moveX = 0;
        int8_t moveY = 0;
        bool shoot = false;
        uint32_t sequence = 0;
    };

    struct PlayerPosition {
        uint32_t playerId = 0;
        float x = 0.0f;
        float y = 0.0f;
        float velocityX = 0.0f;
        float velocityY = 0.0f;
    };

    struct PlayerShoot {
        uint32_t playerId = 0;
        float originX = 0.0f;
        float originY = 0.0f;
        float directionX = 1.0f;
        float directionY = 0.0f;
        uint8_t weaponType = 0;
    };

    struct PlayerDeath {
        uint32_t playerId = 0;
        uint32_t killedBy = 0;
    };

    struct PlayerRespawn {
        uint32_t playerId = 0;
        float x = 0.0f;
        float y = 0.0f;
        int32_t health = 100;
    };

    enum class EntityType : uint8_t {
        PLAYER              = 0,

        PLAYER_MISSILE      = 10,
        PLAYER_LASER        = 11,
        PLAYER_BOMB         = 12,

        ENEMY_BASIC         = 20,
        ENEMY_FAST          = 21,
        ENEMY_TANK          = 22,
        ENEMY_SHOOTER       = 23,
        ENEMY_BOSS          = 24,

        ENEMY_MISSILE       = 30,
        ENEMY_LASER         = 31,

        POWERUP_WEAPON      = 40,
        POWERUP_HEALTH      = 41,
        POWERUP_SHIELD      = 42,
        POWERUP_SPEED       = 43,

        OBSTACLE            = 50,
        WALL                = 51,
    };

    struct EntitySpawn {
        uint32_t entityId = 0;
        EntityType type = EntityType::ENEMY_BASIC;
        float x = 0.0f;
        float y = 0.0f;
        float velocityX = 0.0f;
        float velocityY = 0.0f;
        int32_t health = 100;
    };

    struct EntityDestroy {
        uint32_t entityId = 0;
    };

    struct EntityPosition {
        uint32_t entityId = 0;
        float x = 0.0f;
        float y = 0.0f;
        float velocityX = 0.0f;
        float velocityY = 0.0f;
    };

    struct EntityHealth {
        uint32_t entityId = 0;
        int32_t currentHealth = 0;
        int32_t maxHealth = 100;
    };

    struct ScoreUpdate {
        uint32_t playerId = 0;
        uint32_t score = 0;
    };

    struct GameStart {
        uint8_t levelId = 1;
        uint8_t maxPlayers = 4;
        uint8_t currentPlayers = 0;
        uint32_t seed = 0;
    };

    struct GameEnd {
        bool victory = false;
        uint32_t finalScore = 0;
        uint32_t timePlayed = 0;
    };

    struct LevelChange {
        uint8_t newLevelId = 0;
    };

    struct Ping {
        uint32_t timestamp = 0;
    };

    struct Pong {
        uint32_t originalTimestamp = 0;
        uint32_t serverTimestamp = 0;
    };

    #pragma pack(pop)

}

#endif