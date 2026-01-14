#ifndef SYS_ENEMY_AI_HPP
#define SYS_ENEMY_AI_HPP

#include "../../Lib/Network/Protocol/PayloadTypes.hpp"
#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"
#include <cstdint>
#include <functional>
#include <random>
#include <unordered_map>

namespace rtype {
namespace system {

using EnemyShootCallback = std::function<void(uint32_t enemyNetId, float x, float y)>;

class EnemyAI : public ISystem {
  public:
    EnemyAI(uint32_t seed = 0);
    ~EnemyAI() = default;

    void tick_run(Registry &registry) override;

    void setShootCallback(EnemyShootCallback callback) { _shootCallback = callback; }
    void setContext(ServerContext *ctx) { _context = ctx; }

  private:
    void updateBasicEnemy(Registry &registry, size_t entity);
    void updateFastEnemy(Registry &registry, size_t entity);
    void updateTankEnemy(Registry &registry, size_t entity);
    void updateShooterEnemy(Registry &registry, size_t entity, uint32_t netId);
    void updateBossEnemy(Registry &registry, size_t entity, uint32_t netId);

    EnemyShootCallback _shootCallback;
    ServerContext *_context = nullptr;

    std::mt19937 _rng;
    std::uniform_real_distribution<float> _shootChance;
    std::unordered_map<size_t, float> _shootCooldowns;
};

} // namespace system
} // namespace rtype

#endif