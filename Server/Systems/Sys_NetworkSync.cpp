#include "Sys_NetworkSync.hpp"
#include "../../Ecs/Components/Comp_NetworkId.hpp"
#include "../../Ecs/Components/Comp_Position.hpp"
#include "../../Ecs/Components/Comp_Velocity.hpp"
#include "../../Ecs/Registry/Registry.hpp"
#include <algorithm>

namespace rtype {
namespace system {

void NetworkSync::tick_run(Registry &registry) {
    if (!_context || !_context->broadcastPosition)
        return;

    if (_context->gameState != GameState::RUNNING)
        return;

    _syncTimer += _context->deltaTime;
    if (_syncTimer < _syncInterval)
        return;

    _syncTimer = 0.0f;

    auto &positions = registry.get_components<ecs::component::Position>();
    auto &velocities = registry.get_components<ecs::component::Velocity>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();

    size_t maxSize = std::min({positions.size(), networkIds.size()});

    for (size_t i = 0; i < maxSize; ++i) {
        if (!positions[i] || !networkIds[i])
            continue;

        float vx = 0, vy = 0;
        if (i < velocities.size() && velocities[i]) {
            vx = velocities[i]->x;
            vy = velocities[i]->y;
        }

        _context->broadcastPosition(networkIds[i]->id, positions[i]->x, positions[i]->y, vx, vy);
    }
}

} // namespace system
} // namespace rtype
