/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_DrawUI - System for rendering UI overlays (pause menu, respawn, level transition)
*/

#ifndef SYS_DRAWUI_HPP
#define SYS_DRAWUI_HPP

#include "../Components/Comp_UIOverlay.hpp"
#include "ISystem.hpp"

namespace graphical_rtype {
class IGraphicalLIbrary;
}

namespace ecs {
namespace system {

class DrawUI : public ISystem {
  public:
    explicit DrawUI(graphical_rtype::IGraphicalLIbrary &graphLib);
    ~DrawUI() override = default;

    void tick_run(Registry &registry) override;

  private:
    void renderPauseMenu(Registry &registry, size_t entityIdx);
    void renderRespawnOverlay(Registry &registry, size_t entityIdx);
    void renderLevelTransition(Registry &registry, size_t entityIdx);
    void renderOverlayButton(const component::UIOverlayButton &button, bool isSelected);
    void renderProgressBar(float x, float y, float width, float height, float progress);

    graphical_rtype::IGraphicalLIbrary &_graphicalLib;
};

} // namespace system
} // namespace ecs

#endif // SYS_DRAWUI_HPP
