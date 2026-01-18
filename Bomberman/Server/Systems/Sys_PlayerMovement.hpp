/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PlayerMovement - Process player movement on grid
*/

#ifndef SYS_PLAYER_MOVEMENT_HPP_
#define SYS_PLAYER_MOVEMENT_HPP_

#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class PlayerMovement : public ISystem {
  public:
    explicit PlayerMovement(ServerContext &context);
    ~PlayerMovement() = default;

    void tick_run(Registry &registry) override;

  private:
    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_PLAYER_MOVEMENT_HPP_ */
