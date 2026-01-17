#ifndef SYS_CLEANUP_PROCESSING_HPP
#define SYS_CLEANUP_PROCESSING_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"
#include "Sys_Bounds.hpp"
#include "Sys_ServerLifetime.hpp"

namespace rtype {
namespace system {

class CleanupProcessing : public ISystem {
  public:
    CleanupProcessing() = default;
    ~CleanupProcessing() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setBoundsSystem(Bounds *bounds) { _bounds = bounds; }
    void setLifetimeSystem(ServerLifetime *lifetime) { _lifetime = lifetime; }

  private:
    ServerContext *_context = nullptr;
    Bounds *_bounds = nullptr;
    ServerLifetime *_lifetime = nullptr;
};

} // namespace system
} // namespace rtype

#endif
