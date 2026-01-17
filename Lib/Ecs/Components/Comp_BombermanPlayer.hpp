/*
** EPITECH PROJECT, 2025
** R-Type / Bomberman
** File description:
** Comp_BombermanPlayer - Player-specific data for Bomberman server
*/

#ifndef COMP_BOMBERMAN_PLAYER_HPP
#define COMP_BOMBERMAN_PLAYER_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct BombermanPlayer {
    uint8_t maxBombs;
    uint8_t activeBombs;
    float moveCooldown;
    float invincibilityTime;

    BombermanPlayer(uint8_t max = 1, uint8_t active = 0)
        : maxBombs(max), activeBombs(active), moveCooldown(0.0f), invincibilityTime(2.0f) {}
};

} // namespace component
} // namespace ecs

#endif
