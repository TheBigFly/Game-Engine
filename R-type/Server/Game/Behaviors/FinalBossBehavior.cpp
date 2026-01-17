/*
** EPITECH PROJECT, 2025
** RType
** File description:
** FinalBossBehavior - Implementation
*/

#include "FinalBossBehavior.hpp"
#include "../EnemyConfig.hpp"
#include "../GameConfig.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "Ecs/Components/Comp_Velocity.hpp"
#include "Ecs/Registry/Registry.hpp"
#include <cmath>
#include <iostream>

namespace rtype {
namespace behavior {

void FinalBossBehavior::update(Registry &registry, size_t entity, uint32_t netId,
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
    if (_attackPatterns.find(entity) == _attackPatterns.end()) {
        _attackPatterns[entity] = 0;
    }
    if (_patternTimers.find(entity) == _patternTimers.end()) {
        _patternTimers[entity] = 0.0f;
    }

    if (_cooldowns[entity] > 0) {
        _cooldowns[entity] -= ctx.deltaTime;
    }

    _patternTimers[entity] += ctx.deltaTime;
    if (_patternTimers[entity] >= 8.0f) {
        _patternTimers[entity] = 0.0f;
        _attackPatterns[entity] = (_attackPatterns[entity] + 1) % 3;
    }

    float stopX = config::SCREEN_WIDTH * _stopThreshold;

    if (positions[entity]->x > stopX) {
        velocities[entity]->x = _entrySpeed;
        velocities[entity]->y = 0.0f;
        return;
    }

    _phases[entity] += ctx.deltaTime * 2.0f;

    auto &bossConfig =
        EntityConfigRegistry::getInstance().getConfig(network::payload::EntityType::ENEMY_BOSS_FINAL);

    int pattern = _attackPatterns[entity];
    switch (pattern) {
        case 0:
            // Sinusoidal movement with larger amplitude
            velocities[entity]->x = 0.0f;
            velocities[entity]->y = std::sin(_phases[entity]) * _verticalAmplitude;
            break;
        case 1:
            // Figure-8 pattern
            velocities[entity]->x = std::sin(_phases[entity] * 2.0f) * 30.0f;
            velocities[entity]->y = std::sin(_phases[entity]) * _verticalAmplitude * 0.8f;
            break;
        case 2:
            // Aggressive dash pattern
            velocities[entity]->x = std::cos(_phases[entity] * 3.0f) * 50.0f;
            velocities[entity]->y = std::sin(_phases[entity] * 1.5f) * _verticalAmplitude * 1.2f;
            break;
    }

    float minY = 80.0f;
    float maxY = config::SCREEN_HEIGHT - 80.0f - bossConfig.height;

    if (positions[entity]->y < minY) {
        positions[entity]->y = minY;
        velocities[entity]->y = std::abs(velocities[entity]->y);
    }
    if (positions[entity]->y > maxY) {
        positions[entity]->y = maxY;
        velocities[entity]->y = -std::abs(velocities[entity]->y);
    }

    float minX = stopX - 80.0f;
    float maxX = config::SCREEN_WIDTH - 50.0f;
    if (positions[entity]->x < minX) {
        positions[entity]->x = minX;
        velocities[entity]->x = std::abs(velocities[entity]->x);
    }
    if (positions[entity]->x > maxX) {
        positions[entity]->x = maxX;
        velocities[entity]->x = -std::abs(velocities[entity]->x);
    }

    if (_cooldowns[entity] <= 0 && ctx.shootHeavyCallback) {
        float baseY = positions[entity]->y + bossConfig.height / 2.0f;
        float baseX = positions[entity]->x - 20.0f;

        switch (pattern) {
            case 0:
                // 5-way spread shot with HEAVY missiles
                ctx.shootHeavyCallback(netId, baseX, baseY - 60.0f);
                ctx.shootHeavyCallback(netId, baseX, baseY - 30.0f);
                ctx.shootHeavyCallback(netId, baseX, baseY);
                ctx.shootHeavyCallback(netId, baseX, baseY + 30.0f);
                ctx.shootHeavyCallback(netId, baseX, baseY + 60.0f);
                break;
            case 1:
                // Triple burst with HEAVY missiles
                ctx.shootHeavyCallback(netId, baseX, baseY - 40.0f);
                ctx.shootHeavyCallback(netId, baseX - 10.0f, baseY);
                ctx.shootHeavyCallback(netId, baseX, baseY + 40.0f);
                break;
            case 2:
                // Rapid double shot with HEAVY missiles
                ctx.shootHeavyCallback(netId, baseX, baseY - 20.0f);
                ctx.shootHeavyCallback(netId, baseX, baseY + 20.0f);
                break;
        }
        _cooldowns[entity] = _shootCooldown;
    }
}

} // namespace behavior
} // namespace rtype
