/*
** EPITECH PROJECT, 2025
** RType
** File description:
** BossBehavior - Implementation
*/

#include "BossBehavior.hpp"
#include "../Game/EnemyConfig.hpp"
#include "../Game/GameConfig.hpp"
#include "../Lib/Ecs/Components/Comp_Position.hpp"
#include "../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"
#include <cmath>

namespace rtype {
namespace behavior {

void BossBehavior::update(Registry &registry, size_t entity, uint32_t netId,
                          const BehaviorContext &ctx) {
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;
    if (entity >= positions.size() || !positions[entity].has_value())
        return;

    if (_phases.find(entity) == _phases.end()) {
        _phases[entity] = 0.0f;
    }
    if (_cooldowns.find(entity) == _cooldowns.end()) {
        _cooldowns[entity] = 0.0f;
    }

    if (_cooldowns[entity] > 0) {
        _cooldowns[entity] -= ctx.deltaTime;
    }

    float stopX = config::SCREEN_WIDTH * _stopThreshold;

    if (positions[entity]->x > stopX) {
        velocities[entity]->x = _entrySpeed;
        velocities[entity]->y = 0.0f;
        return;
    }

    _phases[entity] += ctx.deltaTime * 1.5f;

    velocities[entity]->x = 0.0f;
    velocities[entity]->y = std::sin(_phases[entity]) * _verticalAmplitude;

    auto &bossConfig = EntityConfigRegistry::getInstance().getConfig(
        network::payload::EntityType::ENEMY_BOSS);

    float minY = 100.0f;
    float maxY = config::SCREEN_HEIGHT - 100.0f - bossConfig.height;

    if (positions[entity]->y < minY) {
        positions[entity]->y = minY;
        velocities[entity]->y = std::abs(velocities[entity]->y);
    }
    if (positions[entity]->y > maxY) {
        positions[entity]->y = maxY;
        velocities[entity]->y = -std::abs(velocities[entity]->y);
    }

    if (_cooldowns[entity] <= 0 && ctx.shootCallback) {
        float baseY = positions[entity]->y + bossConfig.height / 2.0f;
        ctx.shootCallback(netId, positions[entity]->x - 20.0f, baseY - 30.0f);
        ctx.shootCallback(netId, positions[entity]->x - 20.0f, baseY);
        ctx.shootCallback(netId, positions[entity]->x - 20.0f, baseY + 30.0f);
        _cooldowns[entity] = _shootCooldown;
    }
}

} // namespace behavior
} // namespace rtype
