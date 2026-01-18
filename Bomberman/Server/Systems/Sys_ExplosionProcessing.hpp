/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_ExplosionProcessing - Process explosions, damage players, destroy walls
*/

#ifndef SYS_EXPLOSION_PROCESSING_HPP_
#define SYS_EXPLOSION_PROCESSING_HPP_

#include "../../../Lib/Ecs/Components/Comp_BombermanExplosion.hpp"
#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class ExplosionProcessing : public ISystem {
  public:
    explicit ExplosionProcessing(ServerContext &context);
    ~ExplosionProcessing() = default;

    void tick_run(Registry &registry) override;

  private:
    void applyExplosionDamage(const ecs::component::BombermanExplosion &explosion,
                              Registry &registry);
    void checkPlayerDamage(uint8_t x, uint8_t y, Registry &registry);
    void destroyWalls(const ecs::component::BombermanExplosion &explosion);
    bool checkWallDestruction(uint8_t x, uint8_t y);

    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_EXPLOSION_PROCESSING_HPP_ */
