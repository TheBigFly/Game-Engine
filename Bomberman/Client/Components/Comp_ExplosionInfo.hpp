/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Comp_ExplosionInfo - Explosion info component for Bomberman entities
*/

#ifndef COMP_EXPLOSION_INFO_HPP_
#define COMP_EXPLOSION_INFO_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct ExplosionInfo {
    uint8_t rangeUp = 0;
    uint8_t rangeDown = 0;
    uint8_t rangeLeft = 0;
    uint8_t rangeRight = 0;
    float timer = 0.5f;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_EXPLOSION_INFO_HPP_ */
