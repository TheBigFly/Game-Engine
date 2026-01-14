#ifndef WAVE_MANAGER_HPP
#define WAVE_MANAGER_HPP

#include "GameConfig.hpp"
#include "LevelData.hpp"
#include "LevelLoader.hpp"
#include <cstdint>
#include <functional>
#include <random>

namespace rtype {

using SpawnCallback = std::function<void(network::payload::EntityType, float x, float y)>;

struct ObstacleSpawn {
    network::payload::EntityType type;
    float x;
    float y;
    float width;
    float height;
    int32_t health;
};

using ObstacleSpawnCallback = std::function<void(const ObstacleSpawn &)>;

class WaveManager {
  public:
    WaveManager(uint32_t seed = 0);
    ~WaveManager() = default;

    void loadLevel(uint8_t levelId);
    void loadLevelFromFile(const std::string &path);
    void update(float deltaTime, SpawnCallback onSpawn);

    void setObstacleCallback(ObstacleSpawnCallback callback) { _obstacleCallback = callback; }

    bool isLevelComplete() const;
    bool isBossWave() const;
    uint8_t getCurrentWaveIndex() const { return _currentWaveIndex; }
    uint8_t getTotalWaves() const;
    float getWaveProgress() const;
    const LevelData &getLevelData() const { return _levelData; }

    float getRandomY();
    bool shouldDropPowerup();

    bool checkWaveEndCondition() const;
    void setEnemyCount(uint32_t count) { _currentEnemyCount = count; }

  private:
    void startNextWave();
    void processSpawns(float deltaTime, SpawnCallback onSpawn);
    void processObstacles(float deltaTime);
    void processPowerups(float deltaTime);

    LevelData _levelData;
    uint8_t _currentWaveIndex = 0;
    float _waveTimer = 0.0f;
    float _delayTimer = 0.0f;
    float _scrollDistance = 0.0f;
    bool _inDelay = true;
    bool _levelComplete = false;

    std::vector<bool> _spawnedFlags;
    std::vector<bool> _wallSpawned;
    std::vector<bool> _blockSpawned;
    std::vector<bool> _powerupSpawned;

    uint32_t _currentEnemyCount = 0;

    ObstacleSpawnCallback _obstacleCallback;

    std::mt19937 _rng;
    std::uniform_real_distribution<float> _yDistribution;
    std::uniform_real_distribution<float> _dropChance;
};

} // namespace rtype

#endif
