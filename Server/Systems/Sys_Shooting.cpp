#include "Sys_Shooting.hpp"
#include "../../Ecs/Components/Comp_EntityType.hpp"
#include "../../Ecs/Components/Comp_FireCooldown.hpp"
#include "../../Ecs/Components/Comp_Input.hpp"
#include "../../Ecs/Components/Comp_NetworkId.hpp"
#include "../../Ecs/Components/Comp_Position.hpp"
#include "../../Ecs/Registry/Registry.hpp"
#include "../Game/GameConfig.hpp"
#include <algorithm>

namespace rtype {
namespace system {

void Shooting::tick_run(Registry &registry) {
    _missileRequests.clear();

    if (!_context || _context->gameState != GameState::RUNNING)
        return;

    auto &inputs = registry.get_components<ecs::component::Input>();
    auto &positions = registry.get_components<ecs::component::Position>();
    auto &entityTypes = registry.get_components<ecs::component::EntityTypeComp>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &cooldowns = registry.get_components<ecs::component::FireCooldown>();

    size_t maxSize =
        std::min({inputs.size(), positions.size(), entityTypes.size(), networkIds.size()});

    for (size_t i = 0; i < maxSize; ++i) {
        if (!inputs[i] || !positions[i] || !entityTypes[i] || !networkIds[i])
            continue;

        if (entityTypes[i]->type != network::payload::EntityType::PLAYER)
            continue;

        if (i < cooldowns.size() && cooldowns[i]) {
            cooldowns[i]->update(_context->deltaTime);

            if (inputs[i]->shoot && cooldowns[i]->canFire()) {
                float missileX = positions[i]->x + config::PLAYER_WIDTH;
                float missileY = positions[i]->y + config::PLAYER_HEIGHT / 2.0f -
                                 config::MISSILE_HEIGHT / 2.0f;

                _missileRequests.push_back({networkIds[i]->id, missileX, missileY,
                                            network::payload::EntityType::PLAYER_MISSILE});

                cooldowns[i]->reset();
            }
        }
    }
}

} // namespace system
} // namespace rtype
