#ifndef SYS_GAME_RULES_HPP
#define SYS_GAME_RULES_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace rtype {
namespace system {

class GameRules : public ISystem {
  public:
    GameRules() = default;
    ~GameRules() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }

  private:
    ServerContext *_context = nullptr;
};

} // namespace system
} // namespace rtype

#endif
