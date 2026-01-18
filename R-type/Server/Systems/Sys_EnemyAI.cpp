/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_EnemyAI - Implementation using behavior registry
*/

#include "Sys_EnemyAI.hpp"
#include "../Game/Behaviors/BehaviorRegistry.hpp"
#include "../Game/EnemyConfig.hpp"
#include "Ecs/Components/Comp_EntityType.hpp"
#include "Ecs/Components/Comp_NetworkId.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "Ecs/Components/Comp_Velocity.hpp"
#include "Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

EnemyAI::EnemyAI(uint32_t seed)
    : _rng(seed == 0 ? std::random_device{}() : seed), _shootChance(0.0f, 1.0f) {
    behavior::BehaviorRegistry::getInstance().initializeDefaultBehaviors();
}

void EnemyAI::tick_run(Registry &registry) {
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();

    const auto &entities = registry.get_entity_manager().entity_get_all();

    behavior::BehaviorContext ctx;
    ctx.deltaTime = _context ? _context->deltaTime : 0.016f;
    ctx.shootCallback = _shootCallback;
    ctx.shootHeavyCallback = _shootHeavyCallback;
    ctx.playerShootCallback = _playerShootCallback;

    auto &behaviorRegistry = behavior::BehaviorRegistry::getInstance();
    auto &configRegistry = EntityConfigRegistry::getInstance();

    for (size_t entity : entities) {
        if (entity >= entityTypes.size() || !entityTypes[entity].has_value())
            continue;
        if (entity >= positions.size() || !positions[entity].has_value())
            continue;

        auto type = entityTypes[entity]->type;

        using ET = network::payload::EntityType;
        if (type == ET::PLAYER || type == ET::PLAYER_MISSILE || type == ET::ENEMY_MISSILE ||
            type == ET::ENEMY_MISSILE_HEAVY || type == ET::POWERUP_HEALTH ||
            type == ET::POWERUP_WEAPON || type == ET::POWERUP_SHIELD || type == ET::POWERUP_SPEED ||
            type == ET::WALL || type == ET::OBSTACLE || type == ET::PLAYER_LASER ||
            type == ET::ENEMY_LASER || type == ET::PLAYER_BOMB) {
            continue;
        }

        uint32_t netId = 0;
        if (entity < networkIds.size() && networkIds[entity].has_value()) {
            netId = networkIds[entity]->id;
        }

        const auto &config = configRegistry.getConfig(type);

        auto *behavior = behaviorRegistry.getBehavior(config.behaviorType);
        if (behavior) {
            behavior->update(registry, entity, netId, ctx);
        }
    }
}

} // namespace system
} // namespace rtype
