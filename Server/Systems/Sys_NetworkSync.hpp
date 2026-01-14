#ifndef SYS_NETWORK_SYNC_HPP
#define SYS_NETWORK_SYNC_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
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

    // Max entities per WORLD_UPDATE packet (based on packet size limit of 1024 bytes)
    // Each WorldUpdateEntry is 20 bytes, header is ~20 bytes, so ~40 entities max
    static constexpr size_t MAX_ENTITIES_PER_PACKET = 40;
};

} // namespace system
} // namespace rtype

#endif
