#ifndef SYS_DRAWSPRITE_HPP
#define SYS_DRAWSPRITE_HPP

#include "ISystem.hpp"
#include <chrono>

namespace graphical_rtype {
class GraphicalLibrary;
}

namespace ecs {
namespace system {
class DrawSprite : public ISystem {
  public:
    DrawSprite(graphical_rtype::GraphicalLibrary &graphLib);
    void tick_run(Registry &registry) override;
    void start_cloak();

  private:
    graphical_rtype::GraphicalLibrary &_graphicalLib;
    bool started = false;
    std::chrono::steady_clock::time_point last;
    std::chrono::duration<double> elapsed;
};
} // namespace system
} // namespace ecs
#endif
