#ifndef COMP_GRID_POSITION_HPP
#define COMP_GRID_POSITION_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct GridPosition {
    uint8_t x;
    uint8_t y;

    GridPosition(uint8_t _x = 0, uint8_t _y = 0) : x(_x), y(_y) {}
};

} // namespace component
} // namespace ecs

#endif
