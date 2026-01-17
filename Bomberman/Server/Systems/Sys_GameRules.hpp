/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_GameRules - Check game end conditions
*/

#ifndef SYS_GAME_RULES_HPP_
#define SYS_GAME_RULES_HPP_

#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class GameRules : public ISystem {
  public:
    explicit GameRules(ServerContext &context);
    ~GameRules() = default;

    void tick_run(Registry &registry) override;

  private:
    ServerContext &_context;
    float _elapsedTime = 0.0f;
    static constexpr float GRACE_PERIOD = 2.0f;  // 2 seconds grace period at start
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_GAME_RULES_HPP_ */
