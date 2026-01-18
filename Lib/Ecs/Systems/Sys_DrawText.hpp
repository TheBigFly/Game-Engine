#ifndef SYS_DRAWTEXT_HPP
#define SYS_DRAWTEXT_HPP

#include "ISystem.hpp"

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {
class TextRenderer : public ISystem {
  public:
    TextRenderer(graphical_rtype::IGraphicalLIbrary &graphLib);
    void tick_run(Registry &registry) override;

  private:
    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
};
} // namespace system
} // namespace ecs
#endif
