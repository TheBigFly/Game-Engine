#include "WaveManager.hpp"
#include <iostream>

namespace rtype {

WaveManager::WaveManager(uint32_t seed)
    : _rng(seed == 0 ? std::random_device{}() : seed),
      _yDistribution(50.0f, config::SCREEN_HEIGHT - 50.0f), _dropChance(0.0f, 1.0f) {}

void WaveManager::loadLevel(uint8_t levelId) {
    std::string path = "Server/assets/levels/level" + std::to_string(levelId) + ".json";
    _levelData = LevelLoader::loadFromFile(path);

    if (!_levelData.isValid()) {
        std::cout << "[WaveManager] JSON not found, using default level " << (int)levelId
                  << std::endl;
        _levelData = LevelLoader::getDefaultLevel(levelId);
    }

    _currentWaveIndex = 0;
    _waveTimer = 0.0f;
    _delayTimer = 0.0f;
    _scrollDistance = 0.0f;
    _inDelay = true;
    _levelComplete = false;
    _spawnedFlags.clear();
    _wallSpawned.assign(_levelData.obstacles.walls.size(), false);
    _blockSpawned.assign(_levelData.obstacles.blocks.size(), false);
    _powerupSpawned.assign(_levelData.powerups.size(), false);

    std::cout << "[WaveManager] Loaded level " << (int)_levelData.header.levelId << ": "
              << _levelData.header.name << " (" << _levelData.waves.size() << " waves)"
              << std::endl;
}

void WaveManager::loadLevelFromFile(const std::string &path) {
    _levelData = LevelLoader::loadFromFile(path);

    if (!_levelData.isValid()) {
        std::cerr << "[WaveManager] Failed to load level from: " << path << std::endl;
        return;
    }

    _currentWaveIndex = 0;
    _waveTimer = 0.0f;
    _delayTimer = 0.0f;
    _scrollDistance = 0.0f;
    _inDelay = true;
    _levelComplete = false;
    _spawnedFlags.clear();
    _wallSpawned.assign(_levelData.obstacles.walls.size(), false);
    _blockSpawned.assign(_levelData.obstacles.blocks.size(), false);
    _powerupSpawned.assign(_levelData.powerups.size(), false);
}

void WaveManager::update(float deltaTime, SpawnCallback onSpawn) {
    if (_levelComplete)
        return;

    if (_levelData.waves.empty()) {
        _levelComplete = true;
        return;
    }

    _scrollDistance += std::abs(config::SCROLL_SPEED) * deltaTime;

    processObstacles(deltaTime);
    processPowerups(deltaTime);

    if (_currentWaveIndex >= _levelData.waves.size()) {
        _levelComplete = true;
        std::cout << "[WaveManager] Level complete!" << std::endl;
        return;
    }

    const WaveData &currentWave = _levelData.waves[_currentWaveIndex];

    if (_inDelay) {
        _delayTimer += deltaTime;
        if (_delayTimer >= currentWave.delayBefore) {
            _inDelay = false;
            _delayTimer = 0.0f;
            startNextWave();
        }
        return;
    }

    _waveTimer += deltaTime;
    processSpawns(deltaTime, onSpawn);

    bool shouldEndWave = false;

    if (currentWave.endCondition == WaveEndCondition::TIME) {
        if (_waveTimer >= currentWave.duration) {
            shouldEndWave = true;
        }
    } else {
        if (_waveTimer >= currentWave.duration || _currentEnemyCount == 0) {
            bool allSpawned = true;
            for (bool spawned : _spawnedFlags) {
                if (!spawned) {
                    allSpawned = false;
                    break;
                }
            }
            if (allSpawned && _currentEnemyCount == 0) {
                shouldEndWave = true;
            } else if (_waveTimer >= currentWave.duration) {
                shouldEndWave = true;
            }
        }
    }

    if (shouldEndWave) {
        _currentWaveIndex++;
        _waveTimer = 0.0f;
        _inDelay = true;
        _spawnedFlags.clear();

        if (_currentWaveIndex < _levelData.waves.size()) {
            std::cout << "[WaveManager] Wave " << (int)_currentWaveIndex << "/"
                      << _levelData.waves.size() << " starting soon..." << std::endl;
        }
    }
}

void WaveManager::startNextWave() {
    if (_currentWaveIndex >= _levelData.waves.size())
        return;

    const WaveData &wave = _levelData.waves[_currentWaveIndex];
    _spawnedFlags.resize(wave.spawns.size(), false);

    std::cout << "[WaveManager] Wave " << (int)(_currentWaveIndex + 1) << "/"
              << _levelData.waves.size() << " started! (" << wave.spawns.size() << " enemies";
    if (wave.isBoss)
        std::cout << ", BOSS WAVE";
    if (wave.endCondition == WaveEndCondition::TIME)
        std::cout << ", TIME-BASED";
    std::cout << ")" << std::endl;
}

void WaveManager::processSpawns(float deltaTime, SpawnCallback onSpawn) {
    if (_currentWaveIndex >= _levelData.waves.size())
        return;

    const WaveData &wave = _levelData.waves[_currentWaveIndex];

    for (size_t i = 0; i < wave.spawns.size(); ++i) {
        if (_spawnedFlags[i])
            continue;

        const EnemySpawnData &spawn = wave.spawns[i];
        if (_waveTimer >= spawn.delay) {
            float yPos = spawn.y;
            if (yPos < 0)
                yPos = getRandomY();

            onSpawn(spawn.type, config::ENEMY_SPAWN_X, yPos);
            _spawnedFlags[i] = true;
        }
    }
}

void WaveManager::processObstacles(float deltaTime) {
    if (!_obstacleCallback)
        return;

    for (size_t i = 0; i < _levelData.obstacles.walls.size(); ++i) {
        if (_wallSpawned[i])
            continue;

        const WallData &wall = _levelData.obstacles.walls[i];
        float spawnThreshold = wall.worldX - config::SCREEN_WIDTH;

        if (_scrollDistance >= spawnThreshold) {
            ObstacleSpawn spawn;
            spawn.type = network::payload::EntityType::WALL;
            spawn.x = config::SCREEN_WIDTH;

            if (wall.position == WallPosition::TOP) {
                spawn.y = 0;
            } else {
                spawn.y = config::SCREEN_HEIGHT - wall.height;
            }

            spawn.width = wall.length;
            spawn.height = wall.height;
            spawn.health = 9999;

            _obstacleCallback(spawn);
            _wallSpawned[i] = true;

            std::cout << "[WaveManager] Spawned WALL at y=" << spawn.y << std::endl;
        }
    }

    for (size_t i = 0; i < _levelData.obstacles.blocks.size(); ++i) {
        if (_blockSpawned[i])
            continue;

        const BlockData &block = _levelData.obstacles.blocks[i];
        float spawnThreshold = block.worldX - config::SCREEN_WIDTH;

        if (_scrollDistance >= spawnThreshold) {
            ObstacleSpawn spawn;
            spawn.type = network::payload::EntityType::OBSTACLE;
            spawn.x = config::SCREEN_WIDTH;
            spawn.y = block.y;
            spawn.width = block.width;
            spawn.height = block.height;
            spawn.health = block.health;

            _obstacleCallback(spawn);
            _blockSpawned[i] = true;

            std::cout << "[WaveManager] Spawned BLOCK at y=" << spawn.y << " (health="
                      << spawn.health << ")" << std::endl;
        }
    }
}

void WaveManager::processPowerups(float deltaTime) {
    if (!_obstacleCallback)
        return;

    for (size_t i = 0; i < _levelData.powerups.size(); ++i) {
        if (_powerupSpawned[i])
            continue;

        const PowerupSpawnData &powerup = _levelData.powerups[i];
        float spawnThreshold = powerup.worldX - config::SCREEN_WIDTH;

        if (_scrollDistance >= spawnThreshold) {
            ObstacleSpawn spawn;
            spawn.type = powerup.type;
            spawn.x = config::SCREEN_WIDTH;
            spawn.y = powerup.y;
            spawn.width = config::POWERUP_WIDTH;
            spawn.height = config::POWERUP_HEIGHT;
            spawn.health = 1;

            _obstacleCallback(spawn);
            _powerupSpawned[i] = true;
        }
    }
}

bool WaveManager::isLevelComplete() const { return _levelComplete; }

bool WaveManager::isBossWave() const {
    if (_currentWaveIndex >= _levelData.waves.size())
        return false;
    return _levelData.waves[_currentWaveIndex].isBoss;
}

uint8_t WaveManager::getTotalWaves() const {
    return static_cast<uint8_t>(_levelData.waves.size());
}

float WaveManager::getWaveProgress() const {
    if (_currentWaveIndex >= _levelData.waves.size())
        return 1.0f;
    const WaveData &wave = _levelData.waves[_currentWaveIndex];
    return _waveTimer / wave.duration;
}

bool WaveManager::checkWaveEndCondition() const {
    if (_currentWaveIndex >= _levelData.waves.size())
        return true;

    const WaveData &wave = _levelData.waves[_currentWaveIndex];

    if (wave.endCondition == WaveEndCondition::ALL_DEAD) {
        return _currentEnemyCount == 0;
    }
    return _waveTimer >= wave.duration;
}

float WaveManager::getRandomY() { return _yDistribution(_rng); }

bool WaveManager::shouldDropPowerup() { return _dropChance(_rng) < config::POWERUP_DROP_CHANCE; }

} // namespace rtype
