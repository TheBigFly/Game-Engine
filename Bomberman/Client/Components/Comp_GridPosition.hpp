/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Comp_GridPosition - Grid position component for Bomberman entities
*/

#ifndef COMP_GRID_POSITION_HPP_
#define COMP_GRID_POSITION_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct GridPosition {
    uint8_t gridX = 0;
    uint8_t gridY = 0;
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_GRID_POSITION_HPP_ */
