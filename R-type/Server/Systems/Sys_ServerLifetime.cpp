#include "Sys_ServerLifetime.hpp"
#include "../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

void ServerLifetime::tick_run(Registry &registry) {
    _expired.clear();

    auto &lifetimes = registry.get_components<ecs::component::Lifetime>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();

    const auto &entities = registry.get_entity_manager().entity_get_all();

    for (size_t entity : entities) {
        if (entity >= lifetimes.size() || !lifetimes[entity].has_value())
            continue;

        lifetimes[entity]->elapsed += _context->deltaTime;

        if (lifetimes[entity]->elapsed >= lifetimes[entity]->duration) {
            if (entity < networkIds.size() && networkIds[entity].has_value()) {
                uint32_t netId = networkIds[entity]->id;
                _expired.push_back(netId);
                if (_callback)
                    _callback(netId);
            }
        }
    }
}

} // namespace system
} // namespace rtype