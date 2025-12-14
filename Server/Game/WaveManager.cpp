#include "WaveManager.hpp"
#include <iostream>

namespace rtype {

    WaveManager::WaveManager(uint32_t seed)
        : _rng(seed == 0 ? std::random_device{}() : seed)
        , _yDistribution(50.0f, config::SCREEN_HEIGHT - 50.0f)
        , _dropChance(0.0f, 1.0f)
        , _currentLevel(1, "Default")
    {
    }

    void WaveManager::loadLevel(uint8_t levelId) {
        _currentLevel = LevelFactory::getLevel(levelId);
        _currentWaveIndex = 0;
        _waveTimer = 0.0f;
        _delayTimer = 0.0f;
        _inDelay = true;
        _levelComplete = false;
        _spawnedFlags.clear();

        std::cout << "[WaveManager] Loaded level " << (int)levelId
                  << ": " << _currentLevel.name
                  << " (" << _currentLevel.waves.size() << " waves)" << std::endl;
    }

    void WaveManager::update(float deltaTime, SpawnCallback onSpawn) {
        if (_levelComplete) return;

        if (_currentWaveIndex >= _currentLevel.waves.size()) {
            _levelComplete = true;
            std::cout << "[WaveManager] Level complete!" << std::endl;
            return;
        }

        if (_inDelay) {
            _delayTimer += deltaTime;
            if (_delayTimer >= config::WAVE_DELAY) {
                _inDelay = false;
                _delayTimer = 0.0f;
                startNextWave();
            }
            return;
        }

        _waveTimer += deltaTime;
        processSpawns(deltaTime, onSpawn);

        const Wave& currentWave = _currentLevel.waves[_currentWaveIndex];
        if (_waveTimer >= currentWave.duration) {
            _currentWaveIndex++;
            _waveTimer = 0.0f;
            _inDelay = true;
            _spawnedFlags.clear();

            if (_currentWaveIndex < _currentLevel.waves.size()) {
                std::cout << "[WaveManager] Wave " << (int)_currentWaveIndex
                          << "/" << _currentLevel.waves.size() << " starting soon..." << std::endl;
            }
        }
    }

    void WaveManager::startNextWave() {
        if (_currentWaveIndex >= _currentLevel.waves.size()) return;

        const Wave& wave = _currentLevel.waves[_currentWaveIndex];
        _spawnedFlags.resize(wave.enemies.size(), false);

        std::cout << "[WaveManager] Wave " << (int)(_currentWaveIndex + 1)
                  << "/" << _currentLevel.waves.size()
                  << " started! (" << wave.enemies.size() << " enemies";
        if (wave.isBossWave) std::cout << ", BOSS WAVE";
        std::cout << ")" << std::endl;
    }

    void WaveManager::processSpawns(float deltaTime, SpawnCallback onSpawn) {
        if (_currentWaveIndex >= _currentLevel.waves.size()) return;

        const Wave& wave = _currentLevel.waves[_currentWaveIndex];

        for (size_t i = 0; i < wave.enemies.size(); ++i) {
            if (_spawnedFlags[i]) continue;

            const EnemySpawn& spawn = wave.enemies[i];
            if (_waveTimer >= spawn.delayFromWaveStart) {
                float yPos = spawn.yPosition;
                if (yPos < 0) yPos = getRandomY();

                onSpawn(spawn.type, config::ENEMY_SPAWN_X, yPos);
                _spawnedFlags[i] = true;
            }
        }
    }

    bool WaveManager::isLevelComplete() const { return _levelComplete; }

    bool WaveManager::isBossWave() const {
        if (_currentWaveIndex >= _currentLevel.waves.size()) return false;
        return _currentLevel.waves[_currentWaveIndex].isBossWave;
    }

    uint8_t WaveManager::getTotalWaves() const {
        return static_cast<uint8_t>(_currentLevel.waves.size());
    }

    float WaveManager::getWaveProgress() const {
        if (_currentWaveIndex >= _currentLevel.waves.size()) return 1.0f;
        const Wave& wave = _currentLevel.waves[_currentWaveIndex];
        return _waveTimer / wave.duration;
    }

    float WaveManager::getRandomY() { return _yDistribution(_rng); }

    bool WaveManager::shouldDropPowerup() {
        return _dropChance(_rng) < config::POWERUP_DROP_CHANCE;
    }

}