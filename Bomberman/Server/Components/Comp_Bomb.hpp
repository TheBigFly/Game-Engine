/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Comp_Bomb - Bomb component for Bomberman server
*/

#ifndef COMP_BOMB_SERVER_HPP_
#define COMP_BOMB_SERVER_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct Bomb {
    uint16_t bombId = 0;
    uint8_t ownerId = 0;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    float fuseTimer = 3.0f;
    bool exploded = false;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_BOMB_SERVER_HPP_ */
