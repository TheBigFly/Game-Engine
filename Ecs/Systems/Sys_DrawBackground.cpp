#include "Sys_DrawBackground.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Components/Comp_Drawable.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Scrolling.hpp"
#include "../Registry/Registry.hpp"
#include <algorithm>

namespace ecs {
namespace system {

DrawBackground::DrawBackground(graphical_rtype::GraphicalLibrary &graphLib)
    : _graphicalLib(graphLib) {}

void DrawBackground::tick_run(Registry &registry) {
    auto &positions = registry.get_components<component::Position>();
    auto &drawables = registry.get_components<component::Drawable>();
    auto &scrollings = registry.get_components<component::Scrolling>();

    size_t max_size = std::min({positions.size(), drawables.size(), scrollings.size()});

    for (size_t i = 0; i < max_size; i++) {
        auto &pos_opt = positions[i];
        auto &draw_opt = drawables[i];
        auto &scroll_opt = scrollings[i];

        if (pos_opt && draw_opt && scroll_opt && scroll_opt->isBackground) {
            _graphicalLib.drawBackground(draw_opt->texturePath, pos_opt->x, pos_opt->y,
                                         draw_opt->width, draw_opt->height);
        }
    }
}

} // namespace system
} // namespace ecs
