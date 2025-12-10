#include "Sys_EnemyAI.hpp"
#include "../../Ecs/Registry/Registry.hpp"
#include "../../Ecs/Components/Comp_Position.hpp"
#include "../../Ecs/Components/Comp_Velocity.hpp"
#include "../../Ecs/Components/Comp_NetworkId.hpp"
#include "../../Ecs/Components/Comp_EntityType.hpp"
#include "../Game/GameConfig.hpp"
#include <cmath>

namespace rtype {
    namespace system {

        EnemyAI::EnemyAI(uint32_t seed)
            : _rng(seed == 0 ? std::random_device{}() : seed)
            , _shootChance(0.0f, 1.0f)
        {
        }

        void EnemyAI::tick_run(Registry& registry) {
            auto& positions = registry.get_components<ecs::component::Position>();
            auto& velocities = registry.get_components<ecs::component::Velocity>();
            auto& networkIds = registry.get_components<ecs::component::NetworkId>();
            auto& entityTypes = registry.get_components<ecs::component::EntityTypeComp>();

            const auto& entities = registry.get_entity_manager().entity_get_all();

            for (size_t entity : entities) {
                if (entity >= entityTypes.size() || !entityTypes[entity].has_value()) continue;
                if (entity >= positions.size() || !positions[entity].has_value()) continue;

                auto type = entityTypes[entity]->type;
                uint32_t netId = 0;
                if (entity < networkIds.size() && networkIds[entity].has_value()) {
                    netId = networkIds[entity]->id;
                }

                switch (type) {
                    case network::payload::EntityType::ENEMY_BASIC:
                        updateBasicEnemy(registry, entity);
                        break;
                    case network::payload::EntityType::ENEMY_FAST:
                        updateFastEnemy(registry, entity);
                        break;
                    case network::payload::EntityType::ENEMY_TANK:
                        updateTankEnemy(registry, entity);
                        break;
                    case network::payload::EntityType::ENEMY_SHOOTER:
                        updateShooterEnemy(registry, entity, netId);
                        break;
                    case network::payload::EntityType::ENEMY_BOSS:
                        updateBossEnemy(registry, entity, netId);
                        break;
                    default:
                        break;
                }
            }

            for (auto& [entity, cooldown] : _shootCooldowns) {
                if (cooldown > 0) cooldown -= _deltaTime;
            }
        }

        void EnemyAI::updateBasicEnemy(Registry& registry, size_t entity) {
            auto& velocities = registry.get_components<ecs::component::Velocity>();
            if (entity < velocities.size() && velocities[entity].has_value()) {
                velocities[entity]->x = config::ENEMY_BASIC_SPEED;
                velocities[entity]->y = 0.0f;
            }
        }

        void EnemyAI::updateFastEnemy(Registry& registry, size_t entity) {
            auto& positions = registry.get_components<ecs::component::Position>();
            auto& velocities = registry.get_components<ecs::component::Velocity>();

            if (entity >= velocities.size() || !velocities[entity].has_value()) return;
            if (entity >= positions.size() || !positions[entity].has_value()) return;

            static std::unordered_map<size_t, float> phases;
            if (phases.find(entity) == phases.end()) phases[entity] = 0.0f;

            phases[entity] += _deltaTime * 3.0f;

            velocities[entity]->x = config::ENEMY_FAST_SPEED;
            velocities[entity]->y = std::sin(phases[entity]) * 150.0f;
        }

        void EnemyAI::updateTankEnemy(Registry& registry, size_t entity) {
            auto& velocities = registry.get_components<ecs::component::Velocity>();
            if (entity < velocities.size() && velocities[entity].has_value()) {
                velocities[entity]->x = config::ENEMY_TANK_SPEED;
                velocities[entity]->y = 0.0f;
            }
        }

        void EnemyAI::updateShooterEnemy(Registry& registry, size_t entity, uint32_t netId) {
            auto& positions = registry.get_components<ecs::component::Position>();
            auto& velocities = registry.get_components<ecs::component::Velocity>();

            if (entity >= velocities.size() || !velocities[entity].has_value()) return;
            if (entity >= positions.size() || !positions[entity].has_value()) return;

            velocities[entity]->x = config::ENEMY_SHOOTER_SPEED;

            if (positions[entity]->x < config::SCREEN_WIDTH * 0.7f) {
                velocities[entity]->x = 0.0f;

                if (_shootCooldowns[entity] <= 0 && _shootCallback) {
                    _shootCallback(netId, positions[entity]->x - 20.0f, positions[entity]->y);
                    _shootCooldowns[entity] = config::ENEMY_FIRE_COOLDOWN;
                }
            }
        }

        void EnemyAI::updateBossEnemy(Registry& registry, size_t entity, uint32_t netId) {
            auto& positions = registry.get_components<ecs::component::Position>();
            auto& velocities = registry.get_components<ecs::component::Velocity>();

            if (entity >= velocities.size() || !velocities[entity].has_value()) return;
            if (entity >= positions.size() || !positions[entity].has_value()) return;

            if (positions[entity]->x > config::SCREEN_WIDTH * 0.75f) {
                velocities[entity]->x = -50.0f;
                velocities[entity]->y = 0.0f;
                return;
            }

            static std::unordered_map<size_t, float> bossPhases;
            if (bossPhases.find(entity) == bossPhases.end()) bossPhases[entity] = 0.0f;

            bossPhases[entity] += _deltaTime * 1.5f;

            velocities[entity]->x = 0.0f;
            velocities[entity]->y = std::sin(bossPhases[entity]) * 80.0f;

            float minY = 100.0f;
            float maxY = config::SCREEN_HEIGHT - 100.0f - config::ENEMY_BOSS_HEIGHT;

            if (positions[entity]->y < minY) {
                positions[entity]->y = minY;
                velocities[entity]->y = std::abs(velocities[entity]->y);
            }
            if (positions[entity]->y > maxY) {
                positions[entity]->y = maxY;
                velocities[entity]->y = -std::abs(velocities[entity]->y);
            }

            if (_shootCooldowns[entity] <= 0 && _shootCallback) {
                float baseY = positions[entity]->y + config::ENEMY_BOSS_HEIGHT / 2.0f;
                _shootCallback(netId, positions[entity]->x - 20.0f, baseY - 30.0f);
                _shootCallback(netId, positions[entity]->x - 20.0f, baseY);
                _shootCallback(netId, positions[entity]->x - 20.0f, baseY + 30.0f);
                _shootCooldowns[entity] = config::ENEMY_FIRE_COOLDOWN * 0.5f;
            }
        }

    }
}