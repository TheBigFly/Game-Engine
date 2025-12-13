#ifndef WAVE_MANAGER_HPP
#define WAVE_MANAGER_HPP

#include "Wave.hpp"
#include "GameConfig.hpp"
#include <functional>
#include <random>
#include <cstdint>

namespace rtype {

    using SpawnCallback = std::function<void(network::payload::EntityType, float x, float y)>;

    class WaveManager {
    public:
        WaveManager(uint32_t seed = 0);
        ~WaveManager() = default;

        void loadLevel(uint8_t levelId);
        void update(float deltaTime, SpawnCallback onSpawn);

        bool isLevelComplete() const;
        bool isBossWave() const;
        uint8_t getCurrentWaveIndex() const { return _currentWaveIndex; }
        uint8_t getTotalWaves() const;
        float getWaveProgress() const;

        float getRandomY();
        bool shouldDropPowerup();

    private:
        void startNextWave();
        void processSpawns(float deltaTime, SpawnCallback onSpawn);

        Level _currentLevel;
        uint8_t _currentWaveIndex = 0;
        float _waveTimer = 0.0f;
        float _delayTimer = 0.0f;
        bool _inDelay = true;
        bool _levelComplete = false;

        std::vector<bool> _spawnedFlags;

        std::mt19937 _rng;
        std::uniform_real_distribution<float> _yDistribution;
        std::uniform_real_distribution<float> _dropChance;
    };

}

#endif