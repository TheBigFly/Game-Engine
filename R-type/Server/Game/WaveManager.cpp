#include "WaveManager.hpp"
#include <iostream>

namespace rtype {

WaveManager::WaveManager(uint32_t seed)
    : _rng(seed == 0 ? std::random_device{}() : seed),
      _yDistribution(50.0f, config::SCREEN_HEIGHT - 50.0f), _dropChance(0.0f, 1.0f) {}

void WaveManager::loadLevel(uint8_t levelId) {
    std::string path = "R-type/Server/assets/levels/level" + std::to_string(levelId) + ".json";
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

void WaveManager::loadEndlessLevel() {
    _levelData = LevelData();
    _levelData.header.levelId = 0;
    _levelData.header.name = "Endless Mode";

    _currentWaveIndex = 0;
    _waveTimer = 0.0f;
    _delayTimer = 0.0f;
    _scrollDistance = 0.0f;
    _inDelay = false;
    _levelComplete = false;
    _spawnedFlags.clear();
    _wallSpawned.clear();
    _blockSpawned.clear();
    _powerupSpawned.clear();

    _endlessWaveNumber = 1;
    _endlessSpawnTimer = 0.0f;
    _endlessSpawnInterval = 2.0f;
    _difficultyMultiplier = 1.0f;
    _endlessBossActive = false;
    _endlessFinalBossActive = false;
    _lastBossWave = 0;
    _lastFinalBossWave = 0;

    std::cout << "[WaveManager] Endless mode initialized!" << std::endl;
}

void WaveManager::update(float deltaTime, SpawnCallback onSpawn) {
    if (_levelComplete)
        return;

    _scrollDistance += std::abs(config::SCROLL_SPEED) * deltaTime;

    if (_isEndless) {
        processEndlessSpawns(deltaTime, onSpawn);
        return;
    }

    if (_levelData.waves.empty()) {
        _levelComplete = true;
        return;
    }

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

            std::cout << "[WaveManager] Spawned BLOCK at y=" << spawn.y
                      << " (health=" << spawn.health << ")" << std::endl;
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

bool WaveManager::isEndlessBossWave() const {
    return _isEndless && (_endlessBossActive || _endlessFinalBossActive);
}

uint8_t WaveManager::getTotalWaves() const { return static_cast<uint8_t>(_levelData.waves.size()); }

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

void WaveManager::processEndlessSpawns(float deltaTime, SpawnCallback onSpawn) {
    _waveTimer += deltaTime;
    _endlessSpawnTimer += deltaTime;

    // Check for wave number update (every 30 seconds)
    uint32_t newWaveNumber = static_cast<uint32_t>(_waveTimer / 30.0f) + 1;
    if (newWaveNumber > _endlessWaveNumber) {
        _endlessWaveNumber = newWaveNumber;
        std::cout << "[WaveManager] Endless wave " << _endlessWaveNumber
                  << " (difficulty: " << _difficultyMultiplier << "x)" << std::endl;

        // Final boss every FINAL_BOSS_WAVE_INTERVAL waves (harder, spawns later)
        if (_endlessWaveNumber % FINAL_BOSS_WAVE_INTERVAL == 0 && _endlessWaveNumber > _lastFinalBossWave) {
            _endlessFinalBossActive = true;
            _lastFinalBossWave = _endlessWaveNumber;
            float bossY = config::SCREEN_HEIGHT / 2.0f - 25.0f;
            onSpawn(network::payload::EntityType::ENEMY_BOSS_FINAL, config::ENEMY_SPAWN_X, bossY);
            std::cout << "[WaveManager] FINAL BOSS WAVE! Spawning final boss at wave " << _endlessWaveNumber << std::endl;
        }
        // Normal boss every BOSS_WAVE_INTERVAL waves (but not on final boss waves)
        else if (_endlessWaveNumber % BOSS_WAVE_INTERVAL == 0 && _endlessWaveNumber > _lastBossWave) {
            _endlessBossActive = true;
            _lastBossWave = _endlessWaveNumber;
            float bossY = config::SCREEN_HEIGHT / 2.0f;
            onSpawn(network::payload::EntityType::ENEMY_BOSS, config::ENEMY_SPAWN_X, bossY);
            std::cout << "[WaveManager] BOSS WAVE! Spawning boss at wave " << _endlessWaveNumber << std::endl;
        }
    }

    if (_endlessSpawnTimer >= _endlessSpawnInterval) {
        _endlessSpawnTimer = 0.0f;

        std::uniform_int_distribution<int> enemyTypeDist(0, 100);
        int roll = enemyTypeDist(_rng);

        network::payload::EntityType enemyType;

        if (_difficultyMultiplier < 1.5f) {
            if (roll < 70) {
                enemyType = network::payload::EntityType::ENEMY_BASIC;
            } else if (roll < 90) {
                enemyType = network::payload::EntityType::ENEMY_FAST;
            } else {
                enemyType = network::payload::EntityType::ENEMY_SHOOTER;
            }
        } else if (_difficultyMultiplier < 2.5f) {
            if (roll < 40) {
                enemyType = network::payload::EntityType::ENEMY_BASIC;
            } else if (roll < 65) {
                enemyType = network::payload::EntityType::ENEMY_FAST;
            } else if (roll < 85) {
                enemyType = network::payload::EntityType::ENEMY_SHOOTER;
            } else {
                enemyType = network::payload::EntityType::ENEMY_TANK;
            }
        } else {
            if (roll < 25) {
                enemyType = network::payload::EntityType::ENEMY_BASIC;
            } else if (roll < 50) {
                enemyType = network::payload::EntityType::ENEMY_FAST;
            } else if (roll < 75) {
                enemyType = network::payload::EntityType::ENEMY_SHOOTER;
            } else {
                enemyType = network::payload::EntityType::ENEMY_TANK;
            }
        }

        float yPos = getRandomY();
        onSpawn(enemyType, config::ENEMY_SPAWN_X, yPos);

        _difficultyMultiplier += DIFFICULTY_INCREASE_RATE;
        _endlessSpawnInterval = std::max(MIN_SPAWN_INTERVAL,
                                         2.0f / _difficultyMultiplier);
    }
}

void WaveManager::setEndlessBossDefeated() {
    if (_endlessFinalBossActive) {
        _endlessFinalBossActive = false;
        std::cout << "[WaveManager] Final boss defeated! Continuing endless mode..." << std::endl;
    } else {
        _endlessBossActive = false;
        std::cout << "[WaveManager] Boss defeated! Continuing endless mode..." << std::endl;
    }
}

} // namespace rtype
