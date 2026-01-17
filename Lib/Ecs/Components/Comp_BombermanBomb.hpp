/*
** EPITECH PROJECT, 2025
** R-Type / Bomberman
** File description:
** Comp_BombermanBomb - Bomb-specific data for Bomberman server
*/

#ifndef COMP_BOMBERMAN_BOMB_HPP
#define COMP_BOMBERMAN_BOMB_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct BombermanBomb {
    bool exploded;
    uint8_t range;  // Explosion range (set from player's bombRange at spawn)

    BombermanBomb(uint8_t r = 1) : exploded(false), range(r) {}
};

} // namespace component
} // namespace ecs

#endif
