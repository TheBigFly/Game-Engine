/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Extrapolation system - Implementation
*/

#include "Sys_Extrapolation.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_TargetPosition.hpp"
#include "../Components/Comp_Velocity.hpp"
#include "../Registry/Registry.hpp"
#include <algorithm>

namespace ecs {
namespace system {

void Extrapolation::tick_run(Registry &registry) {
    auto &positions = registry.get_components<component::Position>();
    auto &velocities = registry.get_components<component::Velocity>();
    auto &targetPositions = registry.get_components<component::TargetPosition>();

    size_t maxSize = std::min(positions.size(), velocities.size());
    for (size_t i = 0; i < maxSize; ++i) {
        if (!positions[i] || !velocities[i])
            continue;

        bool hasTargetPosition = (i < targetPositions.size() && targetPositions[i].has_value());
        if (hasTargetPosition)
            continue;

        positions[i]->x += velocities[i]->x * _deltaTime;
        positions[i]->y += velocities[i]->y * _deltaTime;
    }
}

} // namespace system
} // namespace ecs
