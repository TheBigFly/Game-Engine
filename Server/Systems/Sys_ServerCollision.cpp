#include "Sys_ServerCollision.hpp"
#include "../Game/GameConfig.hpp"
#include "../Lib/Ecs/Components/Comp_Collision.hpp"
#include "../Lib/Ecs/Components/Comp_Damage.hpp"
#include "../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../Lib/Ecs/Components/Comp_Health.hpp"
#include "../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../Lib/Ecs/Components/Comp_Owner.hpp"
#include "../Lib/Ecs/Components/Comp_Position.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

void ServerCollision::tick_run(Registry &registry) {
    _collisions.clear();

    auto &positions = registry.get_components<ecs::component::Position>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();
    auto &owners = registry.get_components<ecs::component::Owner>();
    auto &damages = registry.get_components<ecs::component::Damage>();
    auto &collisions = registry.get_components<ecs::component::Collision>();

    const auto &entities = registry.get_entity_manager().entity_get_all();

    std::vector<size_t> collidables;
    for (size_t entity : entities) {
        if (entity < positions.size() && positions[entity].has_value() &&
            entity < entityTypes.size() && entityTypes[entity].has_value() &&
            entity < networkIds.size() && networkIds[entity].has_value()) {
            collidables.push_back(entity);
        }
    }

    for (size_t i = 0; i < collidables.size(); ++i) {
        for (size_t j = i + 1; j < collidables.size(); ++j) {
            size_t eA = collidables[i];
            size_t eB = collidables[j];

            auto typeA = entityTypes[eA]->type;
            auto typeB = entityTypes[eB]->type;

            if (!shouldCollide(typeA, typeB))
                continue;

            float wA, hA, wB, hB;
            getSizeForType(typeA, wA, hA);
            getSizeForType(typeB, wB, hB);

            if (eA < collisions.size() && collisions[eA].has_value()) {
                wA = collisions[eA]->width;
                hA = collisions[eA]->height;
            }
            if (eB < collisions.size() && collisions[eB].has_value()) {
                wB = collisions[eB]->width;
                hB = collisions[eB]->height;
            }

            if (!checkAABB(positions[eA]->x, positions[eA]->y, wA, hA, positions[eB]->x,
                           positions[eB]->y, wB, hB)) {
                continue;
            }

            CollisionEvent event;
            event.entityA_netId = networkIds[eA]->id;
            event.entityB_netId = networkIds[eB]->id;
            event.typeA = typeA;
            event.typeB = typeB;
            event.ownerA =
                (eA < owners.size() && owners[eA].has_value()) ? owners[eA]->networkId : 0;
            event.ownerB =
                (eB < owners.size() && owners[eB].has_value()) ? owners[eB]->networkId : 0;
            event.damageToA = 0;
            event.damageToB = 0;
            event.destroyA = false;
            event.destroyB = false;

            if (isPlayerProjectile(typeA) && isEnemy(typeB)) {
                event.damageToB = (eA < damages.size() && damages[eA].has_value())
                                      ? damages[eA]->amount
                                      : getDamageForType(typeA);
                event.destroyA = true;
            } else if (isPlayerProjectile(typeB) && isEnemy(typeA)) {
                event.damageToA = (eB < damages.size() && damages[eB].has_value())
                                      ? damages[eB]->amount
                                      : getDamageForType(typeB);
                event.destroyB = true;
            } else if (isEnemyProjectile(typeA) && isPlayer(typeB)) {
                event.damageToB = getDamageForType(typeA);
                event.destroyA = true;
            } else if (isEnemyProjectile(typeB) && isPlayer(typeA)) {
                event.damageToA = getDamageForType(typeB);
                event.destroyB = true;
            } else if (isEnemy(typeA) && isPlayer(typeB)) {
                event.damageToB = 30;
            } else if (isEnemy(typeB) && isPlayer(typeA)) {
                event.damageToA = 30;
            } else if (isPowerup(typeA) && isPlayer(typeB)) {
                event.destroyA = true;
            } else if (isPowerup(typeB) && isPlayer(typeA)) {
                event.destroyB = true;
            }
            else if (isObstacle(typeA) && isPlayer(typeB)) {
                event.damageToB = 9999;
            } else if (isObstacle(typeB) && isPlayer(typeA)) {
                event.damageToA = 9999;
            } else if (isObstacle(typeA) && isPlayerProjectile(typeB)) {
                event.destroyB = true;
                if (typeA == network::payload::EntityType::OBSTACLE) {
                    event.damageToA = (eB < damages.size() && damages[eB].has_value())
                                          ? damages[eB]->amount
                                          : getDamageForType(typeB);
                }
            } else if (isObstacle(typeB) && isPlayerProjectile(typeA)) {
                event.destroyA = true;
                if (typeB == network::payload::EntityType::OBSTACLE) {
                    event.damageToB = (eA < damages.size() && damages[eA].has_value())
                                          ? damages[eA]->amount
                                          : getDamageForType(typeA);
                }
            } else if (isObstacle(typeA) && isEnemyProjectile(typeB)) {
                event.destroyB = true;
            } else if (isObstacle(typeB) && isEnemyProjectile(typeA)) {
                event.destroyA = true;
            }

            _collisions.push_back(event);
            if (_callback)
                _callback(event);
        }
    }
}

bool ServerCollision::checkAABB(float x1, float y1, float w1, float h1, float x2, float y2,
                                float w2, float h2) {
    return !(x1 + w1 < x2 || x2 + w2 < x1 || y1 + h1 < y2 || y2 + h2 < y1);
}

void ServerCollision::getSizeForType(network::payload::EntityType type, float &width,
                                     float &height) {
    using ET = network::payload::EntityType;
    switch (type) {
        case ET::PLAYER:
            width = config::PLAYER_WIDTH;
            height = config::PLAYER_HEIGHT;
            break;
        case ET::PLAYER_MISSILE:
            width = config::PLAYER_MISSILE_WIDTH;
            height = config::PLAYER_MISSILE_HEIGHT;
            break;
        case ET::PLAYER_LASER:
            width = config::MISSILE_WIDTH;
            height = config::MISSILE_HEIGHT;
            break;
        case ET::ENEMY_BASIC:
            width = config::ENEMY_BASIC_WIDTH;
            height = config::ENEMY_BASIC_HEIGHT;
            break;
        case ET::ENEMY_FAST:
            width = config::ENEMY_FAST_HEIGHT;
            height = config::ENEMY_FAST_HEIGHT;
            break;
        case ET::ENEMY_TANK:
            width = config::ENEMY_TANK_WIDTH;
            height = config::ENEMY_TANK_HEIGHT;
            break;
        case ET::ENEMY_SHOOTER:
            width = config::ENEMY_BASIC_WIDTH;
            height = config::ENEMY_BASIC_HEIGHT;
            break;
        case ET::ENEMY_BOSS:
            width = config::ENEMY_BOSS_WIDTH;
            height = config::ENEMY_BOSS_HEIGHT;
            break;
        case ET::ENEMY_MISSILE:
        case ET::ENEMY_LASER:
            width = config::MISSILE_WIDTH;
            height = config::MISSILE_HEIGHT;
            break;
        case ET::POWERUP_HEALTH:
        case ET::POWERUP_WEAPON:
        case ET::POWERUP_SHIELD:
        case ET::POWERUP_SPEED:
            width = config::POWERUP_WIDTH;
            height = config::POWERUP_HEIGHT;
            break;
        default:
            width = 32.0f;
            height = 32.0f;
    }
}

int32_t ServerCollision::getDamageForType(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    switch (type) {
        case ET::PLAYER_MISSILE:
            return config::MISSILE_DAMAGE;
        case ET::ENEMY_MISSILE:
            return config::ENEMY_MISSILE_DAMAGE;
        default:
            return 10;
    }
}

bool ServerCollision::shouldCollide(network::payload::EntityType typeA,
                                    network::payload::EntityType typeB) {
    if (isPlayerProjectile(typeA) && isEnemy(typeB))
        return true;
    if (isPlayerProjectile(typeB) && isEnemy(typeA))
        return true;
    if (isEnemyProjectile(typeA) && isPlayer(typeB))
        return true;
    if (isEnemyProjectile(typeB) && isPlayer(typeA))
        return true;
    if (isEnemy(typeA) && isPlayer(typeB))
        return true;
    if (isEnemy(typeB) && isPlayer(typeA))
        return true;
    if (isPowerup(typeA) && isPlayer(typeB))
        return true;
    if (isPowerup(typeB) && isPlayer(typeA))
        return true;
    if (isObstacle(typeA) && isPlayer(typeB))
        return true;
    if (isObstacle(typeB) && isPlayer(typeA))
        return true;
    if (isObstacle(typeA) && isPlayerProjectile(typeB))
        return true;
    if (isObstacle(typeB) && isPlayerProjectile(typeA))
        return true;
    if (isObstacle(typeA) && isEnemyProjectile(typeB))
        return true;
    if (isObstacle(typeB) && isEnemyProjectile(typeA))
        return true;
    return false;
}

bool ServerCollision::isPlayerProjectile(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    return type == ET::PLAYER_MISSILE || type == ET::PLAYER_LASER || type == ET::PLAYER_BOMB;
}

bool ServerCollision::isEnemyProjectile(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    return type == ET::ENEMY_MISSILE || type == ET::ENEMY_LASER;
}

bool ServerCollision::isEnemy(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    return type == ET::ENEMY_BASIC || type == ET::ENEMY_FAST || type == ET::ENEMY_TANK ||
           type == ET::ENEMY_SHOOTER || type == ET::ENEMY_BOSS;
}

bool ServerCollision::isPlayer(network::payload::EntityType type) {
    return type == network::payload::EntityType::PLAYER;
}

bool ServerCollision::isPowerup(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    return type == ET::POWERUP_HEALTH || type == ET::POWERUP_WEAPON || type == ET::POWERUP_SHIELD ||
           type == ET::POWERUP_SPEED;
}

bool ServerCollision::isObstacle(network::payload::EntityType type) {
    using ET = network::payload::EntityType;
    return type == ET::WALL || type == ET::OBSTACLE;
}

} // namespace system
} // namespace rtype