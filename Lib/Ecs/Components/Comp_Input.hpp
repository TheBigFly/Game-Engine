#ifndef COMP_INPUT_HPP
#define COMP_INPUT_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct Input {
    int8_t moveX = 0;
    int8_t moveY = 0;
    bool shoot = false;
    bool attachPod = false;
    uint32_t sequence = 0;

    Input() = default;
    Input(int8_t _moveX, int8_t _moveY, bool _shoot, bool _attachPod = false,
          uint32_t _sequence = 0)
        : moveX(_moveX), moveY(_moveY), shoot(_shoot), attachPod(_attachPod), sequence(_sequence) {}

    void reset() {
        moveX = 0;
        moveY = 0;
        shoot = false;
        attachPod = false;
    }
};

} // namespace component
} // namespace ecs

#endif
