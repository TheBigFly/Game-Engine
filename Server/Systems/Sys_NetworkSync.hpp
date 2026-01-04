#ifndef SYS_NETWORK_SYNC_HPP
#define SYS_NETWORK_SYNC_HPP

#include "../../Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"
#include <functional>

namespace rtype {
namespace system {

class NetworkSync : public ISystem {
  public:
    NetworkSync() = default;
    ~NetworkSync() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setSyncInterval(float interval) { _syncInterval = interval; }

  private:
    ServerContext *_context = nullptr;
    float _syncInterval = 0.05f;
    float _syncTimer = 0.0f;
};

} // namespace system
} // namespace rtype

#endif
