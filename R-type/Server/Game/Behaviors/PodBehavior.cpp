/*
** EPITECH PROJECT, 2026
** R-TYPE
** File description:
** PodBehavior
*/

#include "PodBehavior.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../GameConfig.hpp"
#include <cmath>
#include <random>

namespace rtype {
namespace behavior {

void PodBehavior::update(Registry &registry, size_t entity, uint32_t netId,
                         const BehaviorContext &ctx) {
    auto &podStates = registry.get_components<ecs::component::PodState>();

    if (entity >= podStates.size() || !podStates[entity].has_value()) {
        updateFreeState(registry, entity, netId, ctx);
        return;
    }

    auto &podState = podStates[entity].value();

    if (!podState.isCollected) {
        updateFreeState(registry, entity, netId, ctx);
    } else if (podState.isAttached) {
        updateAttachedState(registry, entity, netId, ctx);
    } else {
        updateCollectedState(registry, entity, netId, ctx);
    }
}

void PodBehavior::updateFreeState(Registry &registry, size_t entity, uint32_t netId,
                                  const BehaviorContext &ctx) {
    auto &velocities = registry.get_components<ecs::component::Velocity>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;

    // Pod stays in place in the world (follows scrolling) until collected
    velocities[entity]->x = config::SCROLL_SPEED;
    velocities[entity]->y = 0.0f;
}

void PodBehavior::updateCollectedState(Registry &registry, size_t entity, uint32_t netId,
                                       const BehaviorContext &ctx) {
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();
    auto &podStates = registry.get_components<ecs::component::PodState>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;
    if (entity >= positions.size() || !positions[entity].has_value())
        return;
    if (entity >= podStates.size() || !podStates[entity].has_value())
        return;

    auto &podState = podStates[entity].value();
    size_t ownerEntity = findOwnerEntity(registry, podState.ownerNetId);

    if (ownerEntity == static_cast<size_t>(-1)) {
        updateFreeState(registry, entity, netId, ctx);
        return;
    }

    if (ownerEntity >= positions.size() || !positions[ownerEntity].has_value()) {
        updateFreeState(registry, entity, netId, ctx);
        return;
    }

    if (_cooldowns.find(entity) == _cooldowns.end()) {
        _cooldowns[entity] = 0.0f;
    }
    if (_oscillationTimer.find(entity) == _oscillationTimer.end()) {
        _oscillationTimer[entity] = 0.0f;
    }

    if (_cooldowns[entity] > 0) {
        _cooldowns[entity] -= ctx.deltaTime;
    }

    _oscillationTimer[entity] += ctx.deltaTime;

    auto &ownerPos = positions[ownerEntity].value();
    auto &podPos = positions[entity].value();

    constexpr float FOLLOW_OFFSET_X = -50.0f;
    constexpr float OSCILLATION_AMPLITUDE = 15.0f;
    constexpr float OSCILLATION_SPEED = 3.0f;

    float oscillationY =
        std::sin(_oscillationTimer[entity] * OSCILLATION_SPEED) * OSCILLATION_AMPLITUDE;

    float targetX = ownerPos.x + FOLLOW_OFFSET_X;
    float targetY = ownerPos.y + oscillationY;

    float dx = targetX - podPos.x;
    float dy = targetY - podPos.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance > 2.0f) {
        float followSpeed = _speed * 1.5f;
        velocities[entity]->x = (dx / distance) * std::abs(followSpeed);
        velocities[entity]->y = (dy / distance) * std::abs(followSpeed);
    } else {
        velocities[entity]->x = 0.0f;
        velocities[entity]->y = 0.0f;
    }

    if (_cooldowns[entity] <= 0 && ctx.playerShootCallback) {
        ctx.playerShootCallback(podState.ownerNetId, podPos.x + 20.0f, podPos.y);
        _cooldowns[entity] = _shootCooldown;
    }
}

void PodBehavior::updateAttachedState(Registry &registry, size_t entity, uint32_t netId,
                                      const BehaviorContext &ctx) {
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();
    auto &podStates = registry.get_components<ecs::component::PodState>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;
    if (entity >= positions.size() || !positions[entity].has_value())
        return;
    if (entity >= podStates.size() || !podStates[entity].has_value())
        return;

    auto &podState = podStates[entity].value();
    size_t ownerEntity = findOwnerEntity(registry, podState.ownerNetId);

    if (ownerEntity == static_cast<size_t>(-1)) {
        podState.isAttached = false;
        podState.isCollected = false;
        podState.ownerNetId = 0;
        return;
    }

    if (ownerEntity >= positions.size() || !positions[ownerEntity].has_value()) {
        podState.isAttached = false;
        podState.isCollected = false;
        podState.ownerNetId = 0;
        return;
    }

    auto &ownerPos = positions[ownerEntity].value();
    auto &podPos = positions[entity].value();

    float targetX = ownerPos.x + _attachOffsetX;
    float targetY = ownerPos.y + (config::PLAYER_HEIGHT / 2.0f) - (config::POD_HEIGHT / 2.0f);

    float dx = targetX - podPos.x;
    float dy = targetY - podPos.y;
    float distance = std::sqrt(dx * dx + dy * dy);

    constexpr float ATTACH_THRESHOLD = 3.0f;
    constexpr float ATTACH_SPEED = 400.0f;

    if (distance > ATTACH_THRESHOLD) {
        velocities[entity]->x = (dx / distance) * ATTACH_SPEED;
        velocities[entity]->y = (dy / distance) * ATTACH_SPEED;
    } else {
        podPos.x = targetX;
        podPos.y = targetY;
        velocities[entity]->x = 0.0f;
        velocities[entity]->y = 0.0f;
    }
}

size_t PodBehavior::findOwnerEntity(Registry &registry, uint32_t ownerNetId) {
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();

    for (size_t i = 0; i < networkIds.size(); ++i) {
        if (networkIds[i].has_value() && networkIds[i]->id == ownerNetId) {
            return i;
        }
    }
    return static_cast<size_t>(-1);
}

} // namespace behavior
} // namespace rtype
