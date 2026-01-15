/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Comp_PlayerInfo - Player info component for Bomberman entities
*/

#ifndef COMP_PLAYER_INFO_HPP_
#define COMP_PLAYER_INFO_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct PlayerInfo {
    uint8_t playerId = 0;
    uint8_t lives = 3;
    uint8_t maxBombs = 1;
    uint8_t activeBombs = 0;
    bool isAlive = true;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_PLAYER_INFO_HPP_ */
