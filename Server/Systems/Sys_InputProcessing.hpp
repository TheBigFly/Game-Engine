#ifndef SYS_INPUT_PROCESSING_HPP
#define SYS_INPUT_PROCESSING_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace rtype {
namespace system {

class InputProcessing : public ISystem {
  public:
    InputProcessing() = default;
    ~InputProcessing() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setPlayerSpeed(float speed) { _playerSpeed = speed; }

  private:
    ServerContext *_context = nullptr;
    float _playerSpeed = 200.0f;
};

} // namespace system
} // namespace rtype

#endif
