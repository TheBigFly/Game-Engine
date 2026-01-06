#include "Sys_DrawSprite.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Components/Comp_Drawable.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Scrolling.hpp"
#include "../Registry/Registry.hpp"
#include <iostream>
#include <map>
#include <vector>

namespace ecs {
namespace system {

DrawSprite::DrawSprite(graphical_rtype::GraphicalLibrary &graphLib) : _graphicalLib(graphLib) {}

void DrawSprite::start_cloak() {
    if (started == true)
        return;
    last = std::chrono::steady_clock::now();
    started = true;
}

void DrawSprite::tick_run(Registry &registry) {
    auto &positions = registry.get_components<component::Position>();
    auto &drawables = registry.get_components<component::Drawable>();
    auto &scrollings = registry.get_components<component::Scrolling>();
    size_t max_size = std::max(positions.size(), drawables.size());

    static int frameCount = 0;
    bool shouldLog = (frameCount++ % 60 == 0);

    std::map<int, std::vector<size_t>> layers;
    for (size_t i = 0; i < max_size; i++) {
        if (i >= positions.size() || i >= drawables.size()) {
            continue;
        }

        auto &pos_opt = positions[i];
        auto &draw_opt = drawables[i];

        // Skip background entities (handled by Sys_DrawBackground)
        if (i < scrollings.size() && scrollings[i].has_value() && scrollings[i]->isBackground) {
            continue;
        }

        if (pos_opt && draw_opt) {
            layers[draw_opt->layer].push_back(i);
        }
    }

    int entityCount = 0;
    elapsed = std::chrono::steady_clock::now() - last;
    for (auto const &[layer, entities] : layers) {
        for (size_t i : entities) {
            if (i >= positions.size() || !positions[i].has_value() || i >= drawables.size() ||
                !drawables[i].has_value()) {
                continue;
            }

            auto &pos = positions[i].value();
            auto &draw = drawables[i].value();

            _graphicalLib.drawSprite(draw.texturePath, pos.x, pos.y, draw.width, draw.height,
                                     draw.rect_height, draw.rect_width, draw.left_corner_width,
                                     draw.left_corner_height, draw.scale, draw.nb_sprites,
                                     draw.current_sprite);
            entityCount++;
            if (elapsed.count() >= 0.5) {
                if (draw.current_sprite == draw.nb_sprites) {
                    draw.current_sprite = 0;
                }
                draw.current_sprite += 1;
            }
        }
    }
    if (elapsed.count() >= 0.5) {
        last = std::chrono::steady_clock::now();
    }

    if (shouldLog && entityCount > 0) {
        std::cout << "[DrawSprite] Rendered " << entityCount << " entities" << std::endl;
    }
}

} // namespace system
} // namespace ecs