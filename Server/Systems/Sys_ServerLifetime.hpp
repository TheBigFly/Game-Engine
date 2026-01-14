#ifndef SYS_SERVER_LIFETIME_HPP
#define SYS_SERVER_LIFETIME_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"
#include <cstdint>
#include <functional>
#include <vector>

namespace rtype {
namespace system {

using LifetimeExpiredCallback = std::function<void(uint32_t networkId)>;

class ServerLifetime : public ISystem {
  public:
    ServerLifetime() = default;
    ~ServerLifetime() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setExpiredCallback(LifetimeExpiredCallback callback) { _callback = callback; }

    const std::vector<uint32_t> &getExpiredEntities() const { return _expired; }
    void clearExpired() { _expired.clear(); }

  private:
    ServerContext *_context = nullptr;
    LifetimeExpiredCallback _callback;
    std::vector<uint32_t> _expired;
};

} // namespace system
} // namespace rtype

#endif