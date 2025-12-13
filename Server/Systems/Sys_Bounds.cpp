#include "Sys_Bounds.hpp"
#include "../../Ecs/Registry/Registry.hpp"
#include "../../Ecs/Components/Comp_Position.hpp"
#include "../../Ecs/Components/Comp_NetworkId.hpp"
#include "../../Ecs/Components/Comp_EntityType.hpp"
#include "../Game/GameConfig.hpp"

namespace rtype {
    namespace system {

        void Bounds::tick_run(Registry& registry) {
            _outOfBounds.clear();

            auto& positions = registry.get_components<ecs::component::Position>();
            auto& networkIds = registry.get_components<ecs::component::NetworkId>();
            auto& entityTypes = registry.get_components<ecs::component::EntityTypeComp>();

            const auto& entities = registry.get_entity_manager().entity_get_all();

            for (size_t entity : entities) {
                if (entity >= positions.size() || !positions[entity].has_value()) continue;
                if (entity >= networkIds.size() || !networkIds[entity].has_value()) continue;
                if (entity >= entityTypes.size() || !entityTypes[entity].has_value()) continue;

                auto type = entityTypes[entity]->type;
                float x = positions[entity]->x;
                float y = positions[entity]->y;

                if (type == network::payload::EntityType::PLAYER) {
                    if (x < 0) positions[entity]->x = 0;
                    if (x > config::SCREEN_WIDTH - config::PLAYER_WIDTH) {
                        positions[entity]->x = config::SCREEN_WIDTH - config::PLAYER_WIDTH;
                    }
                    if (y < 0) positions[entity]->y = 0;
                    if (y > config::SCREEN_HEIGHT - config::PLAYER_HEIGHT) {
                        positions[entity]->y = config::SCREEN_HEIGHT - config::PLAYER_HEIGHT;
                    }
                    continue;
                }

                bool outOfBounds = (x < config::BOUND_LEFT ||
                                    x > config::BOUND_RIGHT ||
                                    y < config::BOUND_TOP ||
                                    y > config::BOUND_BOTTOM);

                if (outOfBounds) {
                    uint32_t netId = networkIds[entity]->id;
                    _outOfBounds.push_back(netId);
                    if (_callback) _callback(netId);
                }
            }
        }

    }
}