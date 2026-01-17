/*
** EPITECH PROJECT, 2025
** RType
** File description:
** LinearBehavior - Implementation
*/

#include "LinearBehavior.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace behavior {

void LinearBehavior::update(Registry &registry, size_t entity, uint32_t netId,
                            const BehaviorContext &ctx) {
    auto &velocities = registry.get_components<ecs::component::Velocity>();

    if (entity < velocities.size() && velocities[entity].has_value()) {
        velocities[entity]->x = _speed;
        velocities[entity]->y = 0.0f;
    }
}

} // namespace behavior
} // namespace rtype
