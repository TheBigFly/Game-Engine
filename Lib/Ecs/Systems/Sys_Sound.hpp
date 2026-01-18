#ifndef SYS_SOUND_HPP_
#define SYS_SOUND_HPP_

#include "ISystem.hpp"
#include <chrono>

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {
class Sound : public ISystem {
  public:
    Sound(graphical_rtype::IGraphicalLIbrary &graphLib);
    void tick_run(Registry &registry) override;

  private:
    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
};
} // namespace system
} // namespace ecs
#endif