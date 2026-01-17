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
    void loadEndlessLevel();
    void update(float deltaTime, SpawnCallback onSpawn);

    void setObstacleCallback(ObstacleSpawnCallback callback) { _obstacleCallback = callback; }
    void setEndlessMode(bool endless) { _isEndless = endless; }
    bool isEndlessMode() const { return _isEndless; }

    bool isLevelComplete() const;
    bool isBossWave() const;
    bool isEndlessBossWave() const;
    void setEndlessBossDefeated();
    uint8_t getCurrentWaveIndex() const { return _currentWaveIndex; }
    uint8_t getTotalWaves() const;
    float getWaveProgress() const;
    const LevelData &getLevelData() const { return _levelData; }
    uint32_t getEndlessWaveNumber() const { return _endlessWaveNumber; }
    float getDifficultyMultiplier() const { return _difficultyMultiplier; }

    float getRandomY();

    bool checkWaveEndCondition() const;
    void setEnemyCount(uint32_t count) { _currentEnemyCount = count; }

  private:
    void startNextWave();
    void processSpawns(float deltaTime, SpawnCallback onSpawn);
    void processObstacles(float deltaTime);
    void processPowerups(float deltaTime);
    void generateEndlessWave();
    void processEndlessSpawns(float deltaTime, SpawnCallback onSpawn);

    LevelData _levelData;
    uint8_t _currentWaveIndex = 0;
    float _waveTimer = 0.0f;
    float _delayTimer = 0.0f;
    float _scrollDistance = 0.0f;
    bool _inDelay = true;
    bool _levelComplete = false;

    // Endless mode
    bool _isEndless = false;
    uint32_t _endlessWaveNumber = 0;
    float _endlessSpawnTimer = 0.0f;
    float _endlessSpawnInterval = 2.0f;
    float _difficultyMultiplier = 1.0f;
    bool _endlessBossActive = false;
    bool _endlessFinalBossActive = false;
    uint32_t _lastBossWave = 0;
    uint32_t _lastFinalBossWave = 0;
    static constexpr float MIN_SPAWN_INTERVAL = 0.5f;
    static constexpr float DIFFICULTY_INCREASE_RATE = 0.02f;
    static constexpr uint32_t BOSS_WAVE_INTERVAL = 5;
    static constexpr uint32_t FINAL_BOSS_WAVE_INTERVAL = 10;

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
