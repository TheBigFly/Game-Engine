#include "Sys_DrawText.hpp"
#include "../Registry/Registry.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Text.hpp"
#include "../Components/Comp_Button.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include <map>
#include <vector>

namespace ecs {
    namespace system {

        TextRenderer::TextRenderer(graphical_rtype::GraphicalLibrary& graphLib)
            : _graphicalLib(graphLib) {}

        void TextRenderer::tick_run(Registry &registry) {
            auto &positions = registry.get_components<component::Position>();
            auto &texts = registry.get_components<component::Text>();
            auto &buttons = registry.get_components<component::Button>();

            size_t max_size = std::max(positions.size(), texts.size());

            std::map<int, std::vector<size_t>> layers;

            for (size_t i = 0; i < max_size; i++) {
                if (i >= positions.size() || i >= texts.size()) {
                    continue;
                }

                auto &pos_opt = positions[i];
                auto &text_opt = texts[i];

                if (pos_opt && text_opt) {
                    layers[text_opt->layer].push_back(i);
                }
            }

            for (auto const& [layer, entities] : layers) {
                for (size_t i : entities) {
                    if (i >= positions.size() || !positions[i].has_value() ||
                        i >= texts.size() || !texts[i].has_value()) {
                        continue;
                    }

                    auto &pos = positions[i].value();
                    auto &text = texts[i].value();

                    std::string displayText = text.content;
                    if (i < buttons.size() && buttons[i].has_value()) {
                        auto &button = *buttons[i];
                        if (button.isHovered && button.isEnabled) {
                            displayText = button.hoverPrefix + displayText + button.hoverSuffix;
                        }
                    }

                    _graphicalLib.drawText(displayText, pos.x, pos.y, text.scale);
                }
            }
        }

    }
}