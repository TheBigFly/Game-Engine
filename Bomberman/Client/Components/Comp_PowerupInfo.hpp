/*
** EPITECH PROJECT, 2025
** Bomberman Client
** File description:
** Comp_PowerupInfo - Powerup component
*/

#ifndef COMP_POWERUP_INFO_HPP_
#define COMP_POWERUP_INFO_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct PowerupInfo {
    uint8_t gridX;
    uint8_t gridY;

    PowerupInfo(uint8_t x = 0, uint8_t y = 0) : gridX(x), gridY(y) {}
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_POWERUP_INFO_HPP_ */
