/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_ButtonInteraction - Button interaction system
*/

#ifndef SYS_BUTTONINTERACTION_HPP
#define SYS_BUTTONINTERACTION_HPP

#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Components/Comp_Button.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Registry/Registry.hpp"
#include "ISystem.hpp"

namespace ecs {
namespace system {

class ButtonInteraction : public ISystem {
  public:
    explicit ButtonInteraction(graphical_rtype::GraphicalLibrary &graphical);
    ~ButtonInteraction() override = default;

    void tick_run(Registry &registry) override;

  private:
    bool isMouseOverButton(float x, float y, float width, float height);

    graphical_rtype::GraphicalLibrary &_graphical;
    bool _previousMouseState = false;
};
} // namespace system
} // namespace ecs
#endif // SYS_BUTTONINTERACTION_HPP