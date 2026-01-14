/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Interpolation system - Implementation
*/

#include "Sys_Interpolation.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_TargetPosition.hpp"
#include "../Registry/Registry.hpp"
#include <algorithm>

namespace ecs {
namespace system {

void Interpolation::tick_run(Registry &registry) {
    auto &positions = registry.get_components<component::Position>();
    auto &targetPositions = registry.get_components<component::TargetPosition>();

    float t = std::min(1.0f, _lerpSpeed * _deltaTime);

    size_t maxSize = std::min(positions.size(), targetPositions.size());
    for (size_t i = 0; i < maxSize; ++i) {
        if (!positions[i] || !targetPositions[i])
            continue;

        positions[i]->x += (targetPositions[i]->x - positions[i]->x) * t;
        positions[i]->y += (targetPositions[i]->y - positions[i]->y) * t;
    }
}

} // namespace system
} // namespace ecs
