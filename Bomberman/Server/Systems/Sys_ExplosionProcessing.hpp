/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_ExplosionProcessing - Process explosions, damage players, destroy walls
*/

#ifndef SYS_EXPLOSION_PROCESSING_HPP_
#define SYS_EXPLOSION_PROCESSING_HPP_

#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "../../../Lib/Ecs/includes/SparseArray.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"
#include "../Components/Comp_Explosion.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class ExplosionProcessing : public ISystem {
  public:
    explicit ExplosionProcessing(ServerContext &context);
    ~ExplosionProcessing() = default;

    void tick_run(Registry &registry) override;

  private:
    void applyExplosionDamage(const component::Explosion &explosion,
                              SparseArray<component::BombermanPlayer> &players);
    void checkPlayerDamage(uint8_t x, uint8_t y,
                           SparseArray<component::BombermanPlayer> &players);
    void destroyWalls(const component::Explosion &explosion);
    bool checkWallDestruction(uint8_t x, uint8_t y);

    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_EXPLOSION_PROCESSING_HPP_ */
