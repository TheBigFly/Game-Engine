/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_EnemyAI - Enemy AI system using behavior registry
*/

#ifndef SYS_ENEMY_AI_HPP
#define SYS_ENEMY_AI_HPP

#include "Ecs/Systems/ISystem.hpp"
#include "Network/Protocol/PayloadTypes.hpp"
#include "ServerContext.hpp"
#include <cstdint>
#include <functional>
#include <random>

namespace rtype {
namespace system {

using EnemyShootCallback = std::function<void(uint32_t enemyNetId, float x, float y)>;
using EnemyShootHeavyCallback = std::function<void(uint32_t enemyNetId, float x, float y)>;
using PlayerShootCallback = std::function<void(uint32_t ownerNetId, float x, float y)>;

class EnemyAI : public ISystem {
  public:
    EnemyAI(uint32_t seed = 0);
    ~EnemyAI() = default;

    void tick_run(Registry &registry) override;

    void setShootCallback(EnemyShootCallback callback) { _shootCallback = callback; }
    void setShootHeavyCallback(EnemyShootHeavyCallback callback) { _shootHeavyCallback = callback; }
    void setPlayerShootCallback(PlayerShootCallback callback) { _playerShootCallback = callback; }
    void setContext(ServerContext *ctx) { _context = ctx; }

  private:
    EnemyShootCallback _shootCallback;
    EnemyShootHeavyCallback _shootHeavyCallback;
    PlayerShootCallback _playerShootCallback;
    ServerContext *_context = nullptr;

    std::mt19937 _rng;
    std::uniform_real_distribution<float> _shootChance;
};

} // namespace system
} // namespace rtype

#endif // SYS_ENEMY_AI_HPP
