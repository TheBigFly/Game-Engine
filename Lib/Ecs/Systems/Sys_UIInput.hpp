/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_UIInput - System for handling UI overlay input (navigation, selection)
*/

#ifndef SYS_UIINPUT_HPP
#define SYS_UIINPUT_HPP

#include <cstddef>

#include "IInputProvider.hpp"
#include "ISystem.hpp"

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {

class UIInput : public ISystem {
  public:
    UIInput(graphical_rtype::IGraphicalLIbrary &graphLib, IInputProvider &inputProvider);
    ~UIInput() override = default;

    void tick_run(Registry &registry) override;

  private:
    void handleOverlayNavigation(Registry &registry, size_t entityIdx);
    void handleMouseHover(Registry &registry, size_t entityIdx);
    bool isMouseOverButton(float btnX, float btnY, float btnWidth, float btnHeight);

    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
    IInputProvider &_inputProvider;
};

} // namespace system
} // namespace ecs

#endif // SYS_UIINPUT_HPP
