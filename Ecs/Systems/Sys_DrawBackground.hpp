#ifndef SYS_DRAWBACKGROUND_HPP
#define SYS_DRAWBACKGROUND_HPP

#include "ISystem.hpp"

namespace graphical_rtype {
class GraphicalLibrary;
}

namespace ecs {
namespace system {

class DrawBackground : public ISystem {
  public:
    DrawBackground(graphical_rtype::GraphicalLibrary &graphLib);
    void tick_run(Registry &registry) override;

  private:
    graphical_rtype::GraphicalLibrary &_graphicalLib;
};

} // namespace system
} // namespace ecs

#endif // SYS_DRAWBACKGROUND_HPP
