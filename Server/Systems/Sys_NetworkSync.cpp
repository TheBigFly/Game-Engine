#include "Sys_NetworkSync.hpp"
#include "../../Lib/Network/Protocol/PayloadTypes.hpp"
#include "../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../Lib/Ecs/Components/Comp_Position.hpp"
#include "../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"
#include <algorithm>

namespace rtype {
namespace system {

void NetworkSync::tick_run(Registry &registry) {
    if (!_context || !_context->broadcastWorldUpdate)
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

    std::vector<network::payload::WorldUpdateEntry> entries;
    entries.reserve(maxSize);

    for (size_t i = 0; i < maxSize; ++i) {
        if (!positions[i] || !networkIds[i])
            continue;

        network::payload::WorldUpdateEntry entry;
        entry.entityId = networkIds[i]->id;
        entry.x = positions[i]->x;
        entry.y = positions[i]->y;

        if (i < velocities.size() && velocities[i]) {
            entry.velocityX = velocities[i]->x;
            entry.velocityY = velocities[i]->y;
        }

        entries.push_back(entry);

        // Split into multiple packets if we exceed max entries per packet
        if (entries.size() >= MAX_ENTITIES_PER_PACKET) {
            _context->broadcastWorldUpdate(entries);
            entries.clear();
        }
    }

    // Send remaining entries
    if (!entries.empty()) {
        _context->broadcastWorldUpdate(entries);
    }
}

} // namespace system
} // namespace rtype
