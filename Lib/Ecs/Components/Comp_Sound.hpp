#ifndef COMP_SOUND_HPP_
#define COMP_SOUND_HPP_

namespace ecs {
namespace component {

enum class EntityType : uint8_t {
    NONE = 13,
    PLAYER = 0,

    PLAYER_MISSILE = 10,
    PLAYER_LASER = 11,
    PLAYER_BOMB = 12,

    ENEMY_BASIC = 20,
    ENEMY_FAST = 21,
    ENEMY_TANK = 22,
    ENEMY_SHOOTER = 23,
    ENEMY_BOSS = 24,

    ENEMY_MISSILE = 30,
    ENEMY_LASER = 31,

    POWERUP_WEAPON = 40,
    POWERUP_HEALTH = 41,
    POWERUP_SHIELD = 42,
    POWERUP_SPEED = 43,

    OBSTACLE = 50,
    WALL = 51,
};

struct Sound {
    bool played = false;
    EntityType entity = EntityType::NONE;
    Sound(bool _played = false, EntityType _entity = EntityType::NONE)
        : played(_played), entity(_entity) {}
};

} // namespace component
} // namespace ecs

#endif
