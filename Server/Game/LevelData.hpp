#ifndef LEVEL_DATA_HPP
#define LEVEL_DATA_HPP

#include "../../Lib/Network/Protocol/PayloadTypes.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace rtype {

enum class WallPosition { TOP, BOTTOM };

enum class WaveEndCondition {
    ALL_DEAD,
    TIME
};

struct WallData {
    WallPosition position = WallPosition::TOP;
    float worldX = 0.0f;
    float length = 100.0f;
    float height = 50.0f;
};

struct BlockData {
    float worldX = 0.0f;
    float y = 0.0f;
    float width = 32.0f;
    float height = 32.0f;
    int32_t health = 50;
    bool destructible = true;
};

struct ObstacleData {
    std::vector<WallData> walls;
    std::vector<BlockData> blocks;
};

struct EnemySpawnData {
    network::payload::EntityType type = network::payload::EntityType::ENEMY_BASIC;
    float delay = 0.0f;
    float y = -1.0f;
};

struct PowerupSpawnData {
    network::payload::EntityType type = network::payload::EntityType::POWERUP_HEALTH;
    float worldX = 0.0f;
    float y = 0.0f;
};

struct WaveData {
    uint8_t id = 0;
    float delayBefore = 3.0f;
    float duration = 10.0f;
    WaveEndCondition endCondition = WaveEndCondition::ALL_DEAD;
    bool isBoss = false;
    std::vector<EnemySpawnData> spawns;
};

struct LevelHeader {
    uint8_t levelId = 1;
    std::string name = "Unnamed Level";
    uint8_t gameMode = 1;
    uint32_t seed = 0;
};

struct LevelData {
    LevelHeader header;
    ObstacleData obstacles;
    std::vector<PowerupSpawnData> powerups;
    std::vector<WaveData> waves;

    bool isValid() const {
        return !waves.empty() && header.levelId > 0;
    }
};

} // namespace rtype

#endif
