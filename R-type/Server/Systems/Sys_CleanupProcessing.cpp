#include "Sys_CleanupProcessing.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

void CleanupProcessing::tick_run(Registry &registry) {
    if (!_context)
        return;

    if (_bounds) {
        for (uint32_t netId : _bounds->getOutOfBoundsEntities()) {
            _context->entitiesToDestroy.push_back({netId, true});
        }
        _bounds->clearOutOfBounds();
    }

    if (_lifetime) {
        for (uint32_t netId : _lifetime->getExpiredEntities()) {
            _context->entitiesToDestroy.push_back({netId, true});
        }
        _lifetime->clearExpired();
    }
}

} // namespace system
} // namespace rtype
