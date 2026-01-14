#ifndef SYS_SCROLLING_HPP
#define SYS_SCROLLING_HPP

#include "ISystem.hpp"

namespace ecs {
namespace system {

class Scrolling : public ISystem {
  public:
    void tick_run(Registry &registry) override;
    void setDeltaTime(float dt) { _deltaTime = dt; }

  private:
    float _deltaTime = 0.016f;
};

} // namespace system
} // namespace ecs

#endif // SYS_SCROLLING_HPP
