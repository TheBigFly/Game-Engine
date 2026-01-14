#ifndef SYS_SOUND_HPP_
#define SYS_SOUND_HPP_

#include "ISystem.hpp"
#include <chrono>

namespace graphical_rtype {
class GraphicalLibrary;
}

namespace ecs {
namespace system {
class Sound : public ISystem {
  public:
    Sound(graphical_rtype::GraphicalLibrary &graphLib);
    void tick_run(Registry &registry) override;

  private:
    graphical_rtype::GraphicalLibrary &_graphicalLib;
};
} // namespace system
} // namespace ecs
#endif