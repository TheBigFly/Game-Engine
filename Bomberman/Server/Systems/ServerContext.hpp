/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** ServerContext - Context for server systems to communicate
*/

#ifndef BOMBERMAN_SERVER_CONTEXT_HPP_
#define BOMBERMAN_SERVER_CONTEXT_HPP_

#include "../../../Lib/Network/Protocol/BombermanPayloads.hpp"
#include "../GameConfig.hpp"
#include "../PlayerData.hpp"
#include <cstdint>
#include <functional>
#include <random>
#include <unordered_map>
#include <vector>

namespace bomberman {
namespace system {

enum class GameState : uint8_t {
    WAITING_PLAYERS = 0,
    RUNNING = 1,
    ENDED = 2,
};

struct BombSpawnRequest {
    uint16_t bombId;
    uint8_t ownerId;
    uint8_t gridX;
    uint8_t gridY;
};

struct BombExplodeRequest {
    uint16_t bombId;
    uint8_t gridX;
    uint8_t gridY;
    uint8_t rangeUp;
    uint8_t rangeDown;
    uint8_t rangeLeft;
    uint8_t rangeRight;
};

struct PlayerHitRequest {
    uint8_t playerId;
    uint8_t remainingLives;
};

struct PlayerEliminatedRequest {
    uint8_t playerId;
    uint8_t killedBy;
};

struct WallDestroyedRequest {
    uint8_t gridX;
    uint8_t gridY;
    bool hasPowerup;
};

struct PowerupSpawnRequest {
    uint8_t gridX;
    uint8_t gridY;
    uint8_t powerupType; // 0 = EXTRA_BOMB, 1 = EXTRA_RANGE, 2 = DASH
};

struct PowerupCollectedRequest {
    uint8_t playerId;
    uint8_t gridX;
    uint8_t gridY;
    uint8_t powerupType;
    uint8_t newMaxBombs;
    uint8_t newBombRange;
    uint8_t newDashRange;
};

struct PlayerStateUpdate {
    uint8_t playerId;
    uint8_t gridX;
    uint8_t gridY;
    uint8_t lives;
    uint8_t maxBombs;
    uint8_t activeBombs;
    bool isAlive;
    uint8_t bombRange;
    uint8_t dashRange;
};

struct ServerContext {
    // Game state
    GameState gameState = GameState::WAITING_PLAYERS;
    float remainingTime = config::GAME_DURATION_SECONDS;
    float deltaTime = 0.0f;

    // Map data
    network::bomberman::CellType map[config::MAP_WIDTH][config::MAP_HEIGHT];
    bool powerupMap[config::MAP_WIDTH][config::MAP_HEIGHT];
    uint8_t powerupTypeMap[config::MAP_WIDTH][config::MAP_HEIGHT]; // Type of powerup at each cell

    // Thread-safe RNG (one per game instance)
    std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> powerupChance{0.0f, 1.0f};

    // Player data (server-side tracking, NOT in ECS)
    std::unordered_map<network::ClientId, PlayerData> *players = nullptr;

    // Requests from systems
    std::vector<BombSpawnRequest> bombSpawnRequests;
    std::vector<BombExplodeRequest> bombExplodeRequests;
    std::vector<PlayerHitRequest> playerHitRequests;
    std::vector<PlayerEliminatedRequest> playerEliminatedRequests;
    std::vector<WallDestroyedRequest> wallDestroyedRequests;
    std::vector<PowerupSpawnRequest> powerupSpawnRequests;
    std::vector<PowerupCollectedRequest> powerupCollectedRequests;
    std::vector<PlayerStateUpdate> playerStateUpdates;
    std::vector<size_t> entitiesToDestroy;

    // Game end info
    uint8_t winnerId = 0;
    uint8_t winnerLives = 0;
    bool isTimeoutWin = false;
    bool isDraw = false;
    bool gameEndRequested = false;

    // Counters
    uint16_t nextBombId = 0;

    void clearRequests() {
        bombSpawnRequests.clear();
        bombExplodeRequests.clear();
        playerHitRequests.clear();
        playerEliminatedRequests.clear();
        wallDestroyedRequests.clear();
        powerupSpawnRequests.clear();
        powerupCollectedRequests.clear();
        playerStateUpdates.clear();
        entitiesToDestroy.clear();
        gameEndRequested = false;
    }

    bool isWalkable(uint8_t gridX, uint8_t gridY) const {
        if (gridX >= config::MAP_WIDTH || gridY >= config::MAP_HEIGHT) {
            return false;
        }
        return map[gridX][gridY] == network::bomberman::CellType::EMPTY ||
               map[gridX][gridY] == network::bomberman::CellType::POWERUP;
    }

    PlayerData *getPlayerByPlayerId(uint8_t playerId) {
        if (!players)
            return nullptr;
        for (auto &[clientId, data] : *players) {
            if (data.playerId == playerId) {
                return &data;
            }
        }
        return nullptr;
    }
};

} // namespace system
} // namespace bomberman

#endif /* !BOMBERMAN_SERVER_CONTEXT_HPP_ */
