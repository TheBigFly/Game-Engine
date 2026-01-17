#ifndef SYS_DAMAGE_PROCESSING_HPP
#define SYS_DAMAGE_PROCESSING_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"
#include "Sys_ServerCollision.hpp"
#include <vector>

namespace rtype {
namespace system {

class DamageProcessing : public ISystem {
  public:
    DamageProcessing() = default;
    ~DamageProcessing() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setCollisionSystem(ServerCollision *collision) { _collision = collision; }

  private:
    void processEntityDamage(Registry &registry, uint32_t entityNetId, int32_t damage,
                             network::payload::EntityType entityType, uint32_t damageSourceOwner);

    uint32_t getScoreForEnemy(network::payload::EntityType type);
    bool shouldDropPod(Registry &registry);
    uint8_t countExistingPods(Registry &registry);

    ServerContext *_context = nullptr;
    ServerCollision *_collision = nullptr;
};

} // namespace system
} // namespace rtype

#endif
