/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_BombUpdate - Update bomb timers and trigger explosions
*/

#ifndef SYS_BOMB_UPDATE_HPP_
#define SYS_BOMB_UPDATE_HPP_

#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class BombUpdate : public ISystem {
  public:
    explicit BombUpdate(ServerContext &context);
    ~BombUpdate() = default;

    void tick_run(Registry &registry) override;

  private:
    uint8_t calculateRange(uint8_t startX, uint8_t startY, int8_t dirX, int8_t dirY,
                           uint8_t maxRange);

    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_BOMB_UPDATE_HPP_ */
