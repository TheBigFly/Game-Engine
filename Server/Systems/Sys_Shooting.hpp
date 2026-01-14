#ifndef SYS_SHOOTING_HPP
#define SYS_SHOOTING_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "../../Network/Protocol/PayloadTypes.hpp"
#include "ServerContext.hpp"
#include <cstdint>
#include <vector>

namespace rtype {
namespace system {

struct MissileSpawnRequest {
    uint32_t ownerNetworkId;
    float x;
    float y;
    network::payload::EntityType missileType;
};

class Shooting : public ISystem {
  public:
    Shooting() = default;
    ~Shooting() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }

    const std::vector<MissileSpawnRequest> &getMissileRequests() const { return _missileRequests; }
    void clearMissileRequests() { _missileRequests.clear(); }

  private:
    ServerContext *_context = nullptr;
    std::vector<MissileSpawnRequest> _missileRequests;

    float _playerWidth = 32.0f;
    float _playerHeight = 16.0f;
    float _missileHeight = 8.0f;
};

} // namespace system
} // namespace rtype

#endif
