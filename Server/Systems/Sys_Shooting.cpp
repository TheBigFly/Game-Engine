#include "Sys_Shooting.hpp"
#include "../Game/EnemyConfig.hpp"
#include "../Game/GameConfig.hpp"
#include "../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../Lib/Ecs/Components/Comp_FireCooldown.hpp"
#include "../Lib/Ecs/Components/Comp_Input.hpp"
#include "../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../Lib/Ecs/Components/Comp_Position.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"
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
    auto &podStates = registry.get_components<ecs::component::PodState>();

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
                bool hasPodAttached = false;
                uint32_t playerNetId = networkIds[i]->id;
                float podX = 0.0f;
                float podY = 0.0f;

                for (size_t j = 0; j < podStates.size(); ++j) {
                    if (podStates[j].has_value() &&
                        podStates[j]->ownerNetId == playerNetId &&
                        podStates[j]->isCollected &&
                        podStates[j]->isAttached) {
                        hasPodAttached = true;
                        if (j < positions.size() && positions[j].has_value()) {
                            podX = positions[j]->x;
                            podY = positions[j]->y;
                        }
                        break;
                    }
                }

                network::payload::EntityType missileType = hasPodAttached
                    ? network::payload::EntityType::PLAYER_LASER
                    : network::payload::EntityType::PLAYER_MISSILE;

                const auto &configRegistry = EntityConfigRegistry::getInstance();
                const auto &missileConfig = configRegistry.getConfig(missileType);
                float missileHeight = missileConfig.height;

                float missileX;
                float missileY;

                if (hasPodAttached) {
                    missileX = podX + config::POD_WIDTH;
                    missileY = podY + (config::POD_HEIGHT / 2.0f) - (missileHeight / 2.0f);
                } else {
                    missileX = positions[i]->x + config::PLAYER_WIDTH;
                    missileY = positions[i]->y + (config::PLAYER_HEIGHT / 2.0f) - (missileHeight / 2.0f);
                }

                _missileRequests.push_back({playerNetId, missileX, missileY, missileType});

                cooldowns[i]->reset();
            }
        }
    }
}

} // namespace system
} // namespace rtype
