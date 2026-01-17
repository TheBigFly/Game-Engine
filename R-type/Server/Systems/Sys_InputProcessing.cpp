#include "Sys_InputProcessing.hpp"
#include "../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../Lib/Ecs/Components/Comp_Input.hpp"
#include "../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"
#include <algorithm>

namespace rtype {
namespace system {

void InputProcessing::tick_run(Registry &registry) {
    if (!_context || _context->gameState != GameState::RUNNING)
        return;

    auto &inputs = registry.get_components<ecs::component::Input>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &podStates = registry.get_components<ecs::component::PodState>();

    size_t maxSize = std::min({inputs.size(), velocities.size(), entityTypes.size()});

    for (size_t i = 0; i < maxSize; ++i) {
        if (!inputs[i] || !velocities[i] || !entityTypes[i])
            continue;

        if (entityTypes[i]->type != network::payload::EntityType::PLAYER)
            continue;

        velocities[i]->x = static_cast<float>(inputs[i]->moveX) * _playerSpeed;
        velocities[i]->y = static_cast<float>(inputs[i]->moveY) * _playerSpeed;

        if (inputs[i]->attachPod && i < networkIds.size() && networkIds[i].has_value()) {
            uint32_t playerNetId = networkIds[i]->id;

            for (size_t j = 0; j < podStates.size(); ++j) {
                if (!podStates[j].has_value())
                    continue;
                if (podStates[j]->ownerNetId != playerNetId)
                    continue;
                if (!podStates[j]->isCollected)
                    continue;

                podStates[j]->isAttached = !podStates[j]->isAttached;
                break;
            }

            inputs[i]->attachPod = false;
        }
    }
}

} // namespace system
} // namespace rtype
