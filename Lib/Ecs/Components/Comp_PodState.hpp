/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** Comp_PodState - Tracks the state of a Pod entity
*/

#ifndef COMP_POD_STATE_HPP
#define COMP_POD_STATE_HPP

#include <cstdint>

namespace ecs {
namespace component {

struct PodState {
    uint32_t ownerNetId = 0;
    bool isCollected = false;
    bool isAttached = false;

    PodState() = default;
    PodState(uint32_t _ownerNetId, bool _isCollected = false, bool _isAttached = false)
        : ownerNetId(_ownerNetId), isCollected(_isCollected), isAttached(_isAttached) {}
};

} // namespace component
} // namespace ecs

#endif // COMP_POD_STATE_HPP
