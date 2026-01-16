#ifndef SERVER_CONTEXT_HPP
#define SERVER_CONTEXT_HPP

#include "../../Lib/Network/Protocol/PayloadTypes.hpp"
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>

namespace rtype {
namespace system {

enum class GameState { WAITING_PLAYERS, RUNNING, LEVEL_TRANSITION, VICTORY, DEFEAT, ENDED };

struct EntityToDestroy {
    uint32_t networkId;
    bool broadcastDestruction = true;
};

struct EntityToSpawn {
    float x;
    float y;
    network::payload::EntityType type;
    float vx = 0;
    float vy = 0;
    int32_t health = 100;
    uint32_t ownerId = 0;
};

struct HealthUpdate {
    uint32_t networkId;
    int32_t damage;
};

struct ScoreUpdate {
    uint32_t playerNetworkId;
    uint32_t points;
};

class ServerContext {
  public:
    float deltaTime = 0.016f;
    float gameTime = 0.0f;
    float syncTimer = 0.0f;
    GameState gameState = GameState::WAITING_PLAYERS;

    std::unordered_map<uint32_t, size_t> *networkToEntity = nullptr;
    std::unordered_map<uint32_t, network::payload::EntityType> *entityTypes = nullptr;

    std::vector<EntityToDestroy> entitiesToDestroy;
    std::vector<EntityToSpawn> entitiesToSpawn;
    std::vector<HealthUpdate> healthUpdates;
    std::vector<ScoreUpdate> scoreUpdates;

    std::vector<uint32_t> playerDeaths;
    std::vector<std::pair<float, float>> podsToSpawn;

    bool victoryTriggered = false;
    bool defeatTriggered = false;

    bool levelComplete = false;
    uint8_t alivePlayerCount = 0;
    uint8_t connectedPlayerCount = 0;

    std::function<void(uint32_t, float, float, float, float)> broadcastPosition;
    std::function<void(uint32_t, int32_t, int32_t)> broadcastHealth;
    std::function<void(uint32_t, uint32_t)> broadcastScore;
    std::function<void(bool)> broadcastGameEnd;
    std::function<void(const std::vector<network::payload::WorldUpdateEntry> &)>
        broadcastWorldUpdate;

    void clear() {
        entitiesToDestroy.clear();
        entitiesToSpawn.clear();
        healthUpdates.clear();
        scoreUpdates.clear();
        playerDeaths.clear();
        podsToSpawn.clear();
        victoryTriggered = false;
        defeatTriggered = false;
    }

    size_t findEntityByNetworkId(uint32_t networkId) const {
        if (!networkToEntity)
            return SIZE_MAX;
        auto it = networkToEntity->find(networkId);
        return (it != networkToEntity->end()) ? it->second : SIZE_MAX;
    }

    network::payload::EntityType getEntityType(uint32_t networkId) const {
        if (!entityTypes)
            return network::payload::EntityType::PLAYER;
        auto it = entityTypes->find(networkId);
        return (it != entityTypes->end()) ? it->second : network::payload::EntityType::PLAYER;
    }

    bool isEnemy(network::payload::EntityType type) const {
        using ET = network::payload::EntityType;
        return type == ET::ENEMY_BASIC || type == ET::ENEMY_FAST || type == ET::ENEMY_TANK ||
               type == ET::ENEMY_SHOOTER || type == ET::ENEMY_BOSS;
    }

    bool hasEnemies() const {
        if (!entityTypes)
            return false;
        for (const auto &[netId, type] : *entityTypes) {
            if (isEnemy(type))
                return true;
        }
        return false;
    }
};

} // namespace system
} // namespace rtype

#endif
