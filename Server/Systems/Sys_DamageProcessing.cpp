#include "Sys_DamageProcessing.hpp"
#include "../Game/GameConfig.hpp"
#include "../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../Lib/Ecs/Components/Comp_Health.hpp"
#include "../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../Lib/Ecs/Components/Comp_Position.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"
#include <random>

namespace rtype {
namespace system {

void DamageProcessing::tick_run(Registry &registry) {
    if (!_context || !_collision || _context->gameState != GameState::RUNNING)
        return;

    auto &healths = registry.get_components<ecs::component::Health>();
    auto &positions = registry.get_components<ecs::component::Position>();

    for (const auto &collision : _collision->getCollisions()) {
        if (collision.damageToA > 0) {
            processEntityDamage(registry, collision.entityA_netId, collision.damageToA,
                                collision.typeA, collision.ownerB);
        }

        if (collision.damageToB > 0) {
            processEntityDamage(registry, collision.entityB_netId, collision.damageToB,
                                collision.typeB, collision.ownerA);
        }

        if (collision.destroyA) {
            _context->entitiesToDestroy.push_back({collision.entityA_netId, true});
        }
        if (collision.destroyB) {
            _context->entitiesToDestroy.push_back({collision.entityB_netId, true});
        }

        using ET = network::payload::EntityType;

        if ((collision.typeA == ET::POD && collision.typeB == ET::PLAYER) ||
            (collision.typeB == ET::POD && collision.typeA == ET::PLAYER)) {
            uint32_t playerNetId =
                (collision.typeA == ET::PLAYER) ? collision.entityA_netId : collision.entityB_netId;
            uint32_t podNetId =
                (collision.typeA == ET::POD) ? collision.entityA_netId : collision.entityB_netId;

            size_t podEntity = _context->findEntityByNetworkId(podNetId);
            auto &podStates = registry.get_components<ecs::component::PodState>();

            bool playerHasPod = false;
            for (size_t i = 0; i < podStates.size(); ++i) {
                if (podStates[i].has_value() && podStates[i]->isCollected &&
                    podStates[i]->ownerNetId == playerNetId) {
                    playerHasPod = true;
                    break;
                }
            }

            if (!playerHasPod && podEntity != SIZE_MAX && podEntity < podStates.size()) {
                if (!podStates[podEntity].has_value()) {
                    registry.add_component<ecs::component::PodState>(
                        podEntity, ecs::component::PodState(playerNetId, true, false));
                } else if (!podStates[podEntity]->isCollected) {
                    podStates[podEntity]->ownerNetId = playerNetId;
                    podStates[podEntity]->isCollected = true;
                    podStates[podEntity]->isAttached = false;
                }
            }
        }
    }

    _collision->clearCollisions();
}

void DamageProcessing::processEntityDamage(Registry &registry, uint32_t entityNetId, int32_t damage,
                                           network::payload::EntityType entityType,
                                           uint32_t damageSourceOwner) {
    size_t entity = _context->findEntityByNetworkId(entityNetId);
    if (entity == SIZE_MAX)
        return;

    auto &healths = registry.get_components<ecs::component::Health>();
    auto &positions = registry.get_components<ecs::component::Position>();

    if (entity >= healths.size() || !healths[entity])
        return;

    healths[entity]->current -= damage;
    _context->healthUpdates.push_back({entityNetId, damage});

    if (healths[entity]->current <= 0) {
        using ET = network::payload::EntityType;

        if (entityType == ET::PLAYER) {
            _context->playerDeaths.push_back(entityNetId);
        } else {
            if (damageSourceOwner != 0) {
                _context->scoreUpdates.push_back({damageSourceOwner, getScoreForEnemy(entityType)});
            }

            if (entity < positions.size() && positions[entity]) {
                if (shouldDropPod(registry)) {
                    _context->podsToSpawn.push_back({positions[entity]->x, positions[entity]->y});
                }
            }

            _context->entitiesToDestroy.push_back({entityNetId, true});
        }
    }
}

uint32_t DamageProcessing::getScoreForEnemy(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    switch (type) {
        case ET::ENEMY_BASIC:
            return config::SCORE_ENEMY_BASIC;
        case ET::ENEMY_FAST:
            return config::SCORE_ENEMY_FAST;
        case ET::ENEMY_TANK:
            return config::SCORE_ENEMY_TANK;
        case ET::ENEMY_SHOOTER:
            return config::SCORE_ENEMY_SHOOTER;
        case ET::ENEMY_BOSS:
            return config::SCORE_ENEMY_BOSS;
        default:
            return 0;
    }
}

bool DamageProcessing::shouldDropPod(Registry &registry) {
    uint8_t existingPods = countExistingPods(registry);
    if (existingPods >= _context->connectedPlayerCount)
        return false;

    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> dis(0.0f, 1.0f);
    return dis(gen) < config::POD_DROP_CHANCE;
}

uint8_t DamageProcessing::countExistingPods(Registry &registry) {
    uint8_t count = 0;
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();

    const auto &entities = registry.get_entity_manager().entity_get_all();
    for (size_t entity : entities) {
        if (entity < entityTypes.size() && entityTypes[entity].has_value()) {
            if (entityTypes[entity]->type == network::payload::EntityType::POD) {
                count++;
            }
        }
    }
    return count;
}

} // namespace system
} // namespace rtype
