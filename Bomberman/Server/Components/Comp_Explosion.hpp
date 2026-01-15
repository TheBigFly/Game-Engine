/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Comp_Explosion - Explosion component for Bomberman server
*/

#ifndef COMP_EXPLOSION_SERVER_HPP_
#define COMP_EXPLOSION_SERVER_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct Explosion {
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t rangeUp = 0;
    uint8_t rangeDown = 0;
    uint8_t rangeLeft = 0;
    uint8_t rangeRight = 0;
    float duration = 0.5f;
    bool damageApplied = false;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_EXPLOSION_SERVER_HPP_ */
