#include "Sys_WaveSpawner.hpp"
#include "../Game/GameConfig.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

void WaveSpawner::tick_run(Registry &registry) {
    if (!_context || !_waveManager)
        return;

    if (_context->gameState != GameState::RUNNING)
        return;

    _waveManager->update(_context->deltaTime,
                         [this](network::payload::EntityType type, float x, float y) {
                             EntityToSpawn spawn;
                             spawn.x = x;
                             spawn.y = y;
                             spawn.type = type;
                             spawn.vx = getSpeedForType(type);
                             spawn.vy = 0;
                             spawn.health = getHealthForType(type);
                             spawn.ownerId = 0;
                             _context->entitiesToSpawn.push_back(spawn);
                         });

    _context->levelComplete = _waveManager->isLevelComplete();
}

int32_t WaveSpawner::getHealthForType(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    switch (type) {
        case ET::ENEMY_BASIC:
            return config::ENEMY_BASIC_HEALTH;
        case ET::ENEMY_FAST:
            return config::ENEMY_FAST_HEALTH;
        case ET::ENEMY_TANK:
            return config::ENEMY_TANK_HEALTH;
        case ET::ENEMY_SHOOTER:
            return config::ENEMY_SHOOTER_HEALTH;
        case ET::ENEMY_BOSS:
            return config::ENEMY_BOSS_HEALTH;
        default:
            return 50;
    }
}

float WaveSpawner::getSpeedForType(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    switch (type) {
        case ET::ENEMY_FAST:
            return config::ENEMY_FAST_SPEED;
        case ET::ENEMY_TANK:
            return config::ENEMY_TANK_SPEED;
        case ET::ENEMY_SHOOTER:
            return config::ENEMY_SHOOTER_SPEED;
        default:
            return config::ENEMY_BASIC_SPEED;
    }
}

} // namespace system
} // namespace rtype
