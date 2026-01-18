/*
** EPITECH PROJECT, 2025
** R-Type / Bomberman
** File description:
** Comp_BombermanExplosion - Explosion-specific data for Bomberman server
*/

#ifndef COMP_BOMBERMAN_EXPLOSION_HPP
#define COMP_BOMBERMAN_EXPLOSION_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct BombermanExplosion {
    uint8_t rangeUp;
    uint8_t rangeDown;
    uint8_t rangeLeft;
    uint8_t rangeRight;
    bool damageApplied;

    BombermanExplosion(uint8_t up = 0, uint8_t down = 0, uint8_t left = 0, uint8_t right = 0)
        : rangeUp(up), rangeDown(down), rangeLeft(left), rangeRight(right), damageApplied(false) {}
};

} // namespace component
} // namespace ecs

#endif
