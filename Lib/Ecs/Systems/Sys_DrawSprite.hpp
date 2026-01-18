#ifndef SYS_DRAWSPRITE_HPP
#define SYS_DRAWSPRITE_HPP

#include "ISystem.hpp"
#include <chrono>

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {
class DrawSprite : public ISystem {
  public:
    DrawSprite(graphical_rtype::IGraphicalLIbrary &graphLib);
    void tick_run(Registry &registry) override;
    void start_cloak();

  private:
    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
    bool started = false;
    std::chrono::steady_clock::time_point last;
    std::chrono::duration<double> elapsed;
};
} // namespace system
} // namespace ecs
#endif
