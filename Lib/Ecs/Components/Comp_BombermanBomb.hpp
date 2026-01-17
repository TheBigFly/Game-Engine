/*
** EPITECH PROJECT, 2025
** R-Type / Bomberman
** File description:
** Comp_BombermanBomb - Bomb-specific data for Bomberman server
*/

#ifndef COMP_BOMBERMAN_BOMB_HPP
#define COMP_BOMBERMAN_BOMB_HPP

namespace ecs {
namespace component {

struct BombermanBomb {
    bool exploded;

    BombermanBomb() : exploded(false) {}
};

} // namespace component
} // namespace ecs

#endif
