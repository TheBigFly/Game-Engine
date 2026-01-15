/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Comp_Powerup - Powerup component for Bomberman server
*/

#ifndef COMP_POWERUP_SERVER_HPP_
#define COMP_POWERUP_SERVER_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

enum class PowerupType : uint8_t {
    EXTRA_BOMB = 0,
};

struct Powerup {
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    PowerupType type = PowerupType::EXTRA_BOMB;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_POWERUP_SERVER_HPP_ */
