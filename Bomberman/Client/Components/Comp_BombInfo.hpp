/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Comp_BombInfo - Bomb info component for Bomberman entities
*/

#ifndef COMP_BOMB_INFO_HPP_
#define COMP_BOMB_INFO_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct BombInfo {
    uint16_t bombId = 0;
    uint8_t ownerId = 0;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_BOMB_INFO_HPP_ */
