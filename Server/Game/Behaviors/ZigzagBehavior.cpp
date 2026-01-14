/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ZigzagBehavior - Implementation
*/

#include "ZigzagBehavior.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include <cmath>

namespace rtype {
namespace behavior {

void ZigzagBehavior::update(Registry &registry, size_t entity, uint32_t netId,
                            const BehaviorContext &ctx) {
    auto &velocities = registry.get_components<ecs::component::Velocity>();

    if (entity >= velocities.size() || !velocities[entity].has_value())
        return;

    if (_phases.find(entity) == _phases.end()) {
        _phases[entity] = 0.0f;
    }

    _phases[entity] += ctx.deltaTime * _frequency;

    velocities[entity]->x = _speed;
    velocities[entity]->y = std::sin(_phases[entity]) * _amplitude;
}

} // namespace behavior
} // namespace rtype
