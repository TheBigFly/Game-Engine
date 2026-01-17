/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ShooterBehavior - Implementation
*/

#include "ShooterBehavior.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../GameConfig.hpp"

namespace rtype {
namespace behavior {

void ShooterBehavior::update(Registry &registry, size_t entity, uint32_t netId,
                             const BehaviorContext &ctx) {
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;
    if (entity >= positions.size() || !positions[entity].has_value())
        return;

    if (_cooldowns.find(entity) == _cooldowns.end()) {
        _cooldowns[entity] = 0.0f;
    }

    if (_cooldowns[entity] > 0) {
        _cooldowns[entity] -= ctx.deltaTime;
    }

    float stopX = config::SCREEN_WIDTH * _stopThreshold;

    if (positions[entity]->x > stopX) {
        velocities[entity]->x = _speed;
        velocities[entity]->y = 0.0f;
    } else {
        velocities[entity]->x = 0.0f;
        velocities[entity]->y = 0.0f;

        if (_cooldowns[entity] <= 0 && ctx.shootCallback) {
            ctx.shootCallback(netId, positions[entity]->x - 20.0f, positions[entity]->y);
            _cooldowns[entity] = _shootCooldown;
        }
    }
}

} // namespace behavior
} // namespace rtype
