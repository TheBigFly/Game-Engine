#ifndef BOMBERMAN_PAYLOADS_HPP
#define BOMBERMAN_PAYLOADS_HPP

#include <cstdint>
#include <cstring>
#include <vector>

namespace network::bomberman {

enum class PacketType : uint8_t {
    BM_PLAYER_INPUT = 100,
    BM_PLAYER_STATE = 101,
    BM_BOMB_SPAWN = 102,
    BM_BOMB_EXPLODE = 103,
    BM_PLAYER_HIT = 104,
    BM_PLAYER_ELIMINATED = 105,
    BM_WALL_DESTROYED = 106,
    BM_POWERUP_SPAWN = 107,
    BM_POWERUP_COLLECTED = 108,
    BM_GAME_STATE = 109,
    BM_GAME_START = 110,
    BM_GAME_END = 111,
    BM_MAP_INIT = 112,
    BM_CONNECT = 113,
    BM_CONNECT_ACK = 114,
    BM_DISCONNECT = 115,
    BM_PING = 116,
    BM_PONG = 117,
};

enum class CellType : uint8_t {
    EMPTY = 0,
    WALL_INDESTRUCTIBLE = 1,
    WALL_DESTRUCTIBLE = 2,
    BOMB = 3,
    POWERUP = 4,
};

enum class PowerupType : uint8_t {
    EXTRA_BOMB = 0,
    EXTRA_RANGE = 1,
    DASH = 2,
};

enum class EntityType : uint8_t {
    PLAYER = 0,
    BOMB = 1,
    EXPLOSION = 2,
    WALL_INDESTRUCTIBLE = 3,
    WALL_DESTRUCTIBLE = 4,
    POWERUP = 5,
    FLOOR = 6,
};

#pragma pack(push, 1)

struct Connect {
    char playerName[32] = {0};

    Connect() = default;
    explicit Connect(const char *name) {
        std::strncpy(playerName, name, 31);
        playerName[31] = '\0';
    }
};

struct ConnectAck {
    uint8_t playerId = 0;
    uint8_t success = 0;
};

struct Disconnect {
    uint8_t playerId = 0;
    uint8_t reason = 0;
};

struct Ping {
    uint32_t timestamp = 0;
};

struct Pong {
    uint32_t originalTimestamp = 0;
    uint32_t serverTimestamp = 0;
};

struct PlayerInput {
    uint8_t playerId = 0;
    int8_t dirX = 0;
    int8_t dirY = 0;
    uint8_t placeBomb = 0;
    uint8_t dash = 0;       // Dash input (Shift key)
    uint32_t sequence = 0;
};

struct PlayerState {
    uint8_t playerId = 0;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t lives = 3;
    uint8_t maxBombs = 1;
    uint8_t activeBombs = 0;
    uint8_t isAlive = 1;
    uint8_t bombRange = 1;  // Current bomb explosion range
    uint8_t dashRange = 0;  // Current dash distance
};

struct BombSpawn {
    uint16_t bombId = 0;
    uint8_t ownerId = 0;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
};

struct BombExplode {
    uint16_t bombId = 0;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t rangeUp = 0;
    uint8_t rangeDown = 0;
    uint8_t rangeLeft = 0;
    uint8_t rangeRight = 0;
};

struct PlayerHit {
    uint8_t playerId = 0;
    uint8_t remainingLives = 0;
};

struct PlayerEliminated {
    uint8_t playerId = 0;
    uint8_t killedBy = 0;
};

struct WallDestroyed {
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t hasPowerup = 0;
};

struct PowerupSpawn {
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t powerupType = 0;
};

struct PowerupCollected {
    uint8_t playerId = 0;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t powerupType = 0;    // Which powerup was collected
    uint8_t newMaxBombs = 0;
    uint8_t newBombRange = 0;
    uint8_t newDashRange = 0;
};

struct GameState {
    uint16_t remainingTimeSeconds = 180;
    uint8_t playerCount = 0;
    PlayerState players[4];
};

struct GameStart {
    uint8_t playerCount = 0;
    uint8_t localPlayerId = 0;
    uint16_t gameDurationSeconds = 180;
};

struct GameEnd {
    uint8_t winnerId = 0;
    uint8_t isTimeout = 0;
    uint8_t winnerLives = 0;
    uint8_t isDraw = 0;
};

struct MapCell {
    uint8_t type = 0;
};

struct MapInit {
    uint8_t width = 15;
    uint8_t height = 13;
    MapCell cells[15 * 13];
};

#pragma pack(pop)

constexpr uint8_t MAP_WIDTH = 15;
constexpr uint8_t MAP_HEIGHT = 13;
constexpr uint16_t GAME_DURATION_SECONDS = 180;
constexpr uint8_t MAX_PLAYERS = 4;
constexpr uint8_t INITIAL_LIVES = 3;
constexpr uint8_t INITIAL_MAX_BOMBS = 1;
constexpr uint8_t POWERUP_MAX_BOMBS = 2;
constexpr float BOMB_FUSE_TIME = 3.0f;
constexpr uint8_t MAX_EXPLOSION_RANGE = 15;  // Max range (full map width)

struct PlayerSpawnPosition {
    uint8_t x;
    uint8_t y;
};

constexpr PlayerSpawnPosition PLAYER_SPAWN_POSITIONS[4] = {
    {1, 1},
    {13, 1},
    {1, 11},
    {13, 11},
};

} // namespace network::bomberman

#endif
