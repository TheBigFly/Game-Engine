#include "Sys_InputProcessing.hpp"
#include "../../Ecs/Components/Comp_EntityType.hpp"
#include "../../Ecs/Components/Comp_Input.hpp"
#include "../../Ecs/Components/Comp_Velocity.hpp"
#include "../../Ecs/Registry/Registry.hpp"
#include <algorithm>

namespace rtype {
namespace system {

void InputProcessing::tick_run(Registry &registry) {
    if (!_context || _context->gameState != GameState::RUNNING)
        return;

    auto &inputs = registry.get_components<ecs::component::Input>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();

    size_t maxSize =
        std::min({inputs.size(), velocities.size(), entityTypes.size()});

    for (size_t i = 0; i < maxSize; ++i) {
        if (!inputs[i] || !velocities[i] || !entityTypes[i])
            continue;

        if (entityTypes[i]->type != network::payload::EntityType::PLAYER)
            continue;

        velocities[i]->x = static_cast<float>(inputs[i]->moveX) * _playerSpeed;
        velocities[i]->y = static_cast<float>(inputs[i]->moveY) * _playerSpeed;
    }
}

} // namespace system
} // namespace rtype
