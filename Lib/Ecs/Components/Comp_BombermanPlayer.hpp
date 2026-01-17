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
    uint8_t bombRange;      // Current bomb explosion range
    uint8_t dashRange;      // Current dash distance (0 = no dash)
    float moveCooldown;
    float invincibilityTime;
    float dashCooldown;     // Time until next dash is available

    BombermanPlayer(uint8_t max = 1, uint8_t active = 0, uint8_t range = 1, uint8_t dash = 0)
        : maxBombs(max), activeBombs(active), bombRange(range), dashRange(dash),
          moveCooldown(0.0f), invincibilityTime(2.0f), dashCooldown(0.0f) {}
};

} // namespace component
} // namespace ecs

#endif
