#ifndef PAYLOAD_TYPES_HPP
#define PAYLOAD_TYPES_HPP

#include <cstdint>
#include <cstring>

namespace network::payload {

#pragma pack(push, 1)

struct Connect {
    char playerName[32] = {0};

    Connect() = default;
    explicit Connect(const char *name) {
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
    uint8_t playerId = 0;
    int8_t moveX = 0;
    int8_t moveY = 0;
    bool shoot = false;
    bool attachPod = false;
    uint32_t sequence = 0;
};

struct PlayerPosition {
    uint8_t playerId = 0;
    float x = 0.0f;
    float y = 0.0f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
};

struct PlayerShoot {
    uint8_t playerId = 0;
    float originX = 0.0f;
    float originY = 0.0f;
    float directionX = 1.0f;
    float directionY = 0.0f;
    uint8_t weaponType = 0;
};

struct PlayerDeath {
    uint8_t playerId = 0;
    uint32_t killedBy = 0;
};

struct PlayerRespawn {
    uint8_t playerId = 0;
    float x = 0.0f;
    float y = 0.0f;
    int32_t health = 100;
};

enum class EntityType : uint8_t {
    PLAYER = 0,

    PLAYER_MISSILE = 10,
    PLAYER_LASER = 11,
    PLAYER_BOMB = 12,

    ENEMY_BASIC = 20,
    ENEMY_FAST = 21,
    ENEMY_TANK = 22,
    ENEMY_SHOOTER = 23,
    ENEMY_BOSS = 24,
    POD = 25,
    ENEMY_BOSS_FINAL = 26,

    ENEMY_MISSILE = 30,
    ENEMY_LASER = 31,
    ENEMY_MISSILE_HEAVY = 32,

    POWERUP_WEAPON = 40,
    POWERUP_HEALTH = 41,
    POWERUP_SHIELD = 42,
    POWERUP_SPEED = 43,

    OBSTACLE = 50,
    WALL = 51,
};

struct EntitySpawn {
    uint32_t entityId = 0;
    EntityType type = EntityType::ENEMY_BASIC;
    float x = 0.0f;
    float y = 0.0f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    int32_t health = 100;
    float width = 0.0f;
    float height = 0.0f;
    uint8_t playerIndex = 0; // Used to identify player sprite (0-3)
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
    int32_t entityId = 0;
    int8_t currentHealth = 0;
    int8_t maxHealth = 100;
};

struct WorldUpdateEntry {
    uint32_t entityId = 0;
    float x = 0.0f;
    float y = 0.0f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
};

struct WorldUpdateHeader {
    uint8_t entityCount = 0;
};

struct ScoreUpdate {
    uint8_t playerId = 0;
    uint32_t score = 0;
};

struct GameStart {
    uint8_t levelId = 0;
    uint8_t maxPlayers = 4;
    uint8_t currentPlayers = 0;
    uint32_t seed = 0;
};

struct GameEnd {
    bool victory = false;
    uint32_t finalScore = 0;
    uint32_t timePlayed = 0;
    uint8_t playerCount = 0;
    uint32_t player1Score = 0;
    uint32_t player2Score = 0;
    uint32_t player3Score = 0;
    uint32_t player4Score = 0;
    // Endless mode specific data
    bool isEndlessMode = false;
    uint32_t waveReached = 0;
    float survivalTime = 0.0f;
};

struct LevelChange {
    uint8_t newLevelId = 0;
};

struct LevelTransition {
    uint8_t completedLevel = 0;
    uint8_t nextLevel = 0;
    uint32_t player1Score = 0;
    uint32_t player2Score = 0;
    uint32_t player3Score = 0;
    uint32_t player4Score = 0;
};

struct PlayerReady {
    bool ready = false;
};

struct ReadyStatus {
    uint8_t playerCount = 0;
    uint8_t readyCount = 0;
    bool player1Ready = false;
    bool player2Ready = false;
    bool player3Ready = false;
    bool player4Ready = false;
};

struct RespawnCountdown {
    float timeRemaining = 0.0f;
    float totalTime = 0.0f;
};

struct EndlessInfo {
    uint32_t waveNumber = 0;
    float survivalTime = 0.0f;
    float difficultyMultiplier = 1.0f;
    bool bossActive = false;
};

struct Ping {
    uint32_t timestamp = 0;
};

struct Pong {
    uint32_t originalTimestamp = 0;
    uint32_t serverTimestamp = 0;
};

struct LobbyInfo {
    uint8_t server_id = 0;
    uint8_t status = 0;
    char client_name_0[32] = {0};
    char client_name_1[32] = {0};
    char client_name_2[32] = {0};
    char client_name_3[32] = {0};

    LobbyInfo() = default;

    void setClientName(int index, const char *name) {
        char *target = nullptr;
        switch (index) {
            case 0:
                target = client_name_0;
                break;
            case 1:
                target = client_name_1;
                break;
            case 2:
                target = client_name_2;
                break;
            case 3:
                target = client_name_3;
                break;
            default:
                return;
        }
        std::strncpy(target, name, 31);
        target[31] = '\0';
    }

    const char *getClientName(int index) const {
        switch (index) {
            case 0:
                return client_name_0;
            case 1:
                return client_name_1;
            case 2:
                return client_name_2;
            case 3:
                return client_name_3;
            default:
                return "";
        }
    }

    int getPlayerCount() const {
        int count = 0;
        if (client_name_0[0] != '\0')
            count++;
        if (client_name_1[0] != '\0')
            count++;
        if (client_name_2[0] != '\0')
            count++;
        if (client_name_3[0] != '\0')
            count++;
        return count;
    }

    bool isFull() const { return getPlayerCount() >= 4; }
    bool isEmpty() const { return getPlayerCount() == 0; }
};

struct ConnectResponse {
    uint8_t status = 0;
};

struct LobbyList {
    uint8_t lobby_count = 0;
    LobbyInfo lobbies[16];

    LobbyList() = default;
};

struct LobbyCreate {
    uint8_t name_size = 0;
    char name[32] = {0};

    LobbyCreate() = default;
    explicit LobbyCreate(const char *playerName) {
        name_size = std::strlen(playerName);
        if (name_size > 31)
            name_size = 31;
        std::strncpy(name, playerName, name_size);
        name[31] = '\0';
    }
};

struct LobbyCreateAck {
    uint8_t status = 0;
    LobbyInfo lobby;

    LobbyCreateAck() = default;
};

struct LobbyJoin {
    uint8_t lobby_id = 0;

    LobbyJoin() = default;
    explicit LobbyJoin(uint8_t id) : lobby_id(id) {}
};

struct LobbyJoinAck {
    uint8_t status = 0;

    LobbyJoinAck() = default;
};

struct LobbyGameEnd {
    uint8_t code_info = 0;

    LobbyGameEnd() = default;
};

struct LobbyLaunch {
    uint8_t server_id = 0;

    LobbyLaunch() = default;
    explicit LobbyLaunch(uint8_t id) : server_id(id) {}
};

struct LobbyLeave {
    uint8_t server_id = 0;

    LobbyLeave() = default;
    explicit LobbyLeave(uint8_t id) : server_id(id) {}
};

struct LobbyLeaveAck {
    uint8_t status = 0;

    LobbyLeaveAck() = default;
};

#pragma pack(pop)

} // namespace network::payload

#endif