#ifndef SYS_DRAWBACKGROUND_HPP
#define SYS_DRAWBACKGROUND_HPP

#include "ISystem.hpp"

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {

class DrawBackground : public ISystem {
  public:
    DrawBackground(graphical_rtype::IGraphicalLIbrary &graphLib);
    void tick_run(Registry &registry) override;

  private:
    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
};

} // namespace system
} // namespace ecs

#endif // SYS_DRAWBACKGROUND_HPP
