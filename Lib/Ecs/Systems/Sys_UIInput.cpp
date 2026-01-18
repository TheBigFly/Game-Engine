/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_UIInput - System for handling UI overlay input implementation
*/

#include "Sys_UIInput.hpp"
#include "../Components/Comp_Sound.hpp"
#include "../Components/Comp_UIInput.hpp"
#include "../Components/Comp_UIOverlay.hpp"
#include "../Registry/Registry.hpp"
#include "../../Graphical/GraphicalLibrary.hpp"

namespace ecs {
namespace system {

namespace Key = graphical_rtype::Key;

UIInput::UIInput(graphical_rtype::IGraphicalLIbrary &graphLib, IInputProvider &inputProvider)
    : _graphicalLib(graphLib), _inputProvider(inputProvider) {}

void UIInput::tick_run(Registry &registry) {
    auto &overlays = registry.get_components<component::UIOverlay>();

    for (size_t i = 0; i < overlays.size(); ++i) {
        if (!overlays[i].has_value())
            continue;

        auto &overlay = *overlays[i];
        if (!overlay.isVisible)
            continue;

        handleOverlayNavigation(registry, i);
        handleMouseHover(registry, i);
    }
}

void UIInput::handleOverlayNavigation(Registry &registry, size_t entityIdx) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    auto &overlay = *overlays[entityIdx];

    if (overlay.buttons.empty())
        return;

    bool playSoundOnNav = false;
    int maxIndex = static_cast<int>(overlay.buttons.size()) - 1;

    if (_inputProvider.isKeyJustPressed(Key::Up) || _inputProvider.isKeyJustPressed('W')) {
        if (overlay.selectedButtonIndex > 0) {
            overlay.selectedButtonIndex--;
            playSoundOnNav = true;
        }
    }
    if (_inputProvider.isKeyJustPressed(Key::Down) || _inputProvider.isKeyJustPressed('S')) {
        if (overlay.selectedButtonIndex < maxIndex) {
            overlay.selectedButtonIndex++;
            playSoundOnNav = true;
        }
    }

    if (playSoundOnNav) {
        auto &sounds = registry.get_components<component::Sound>();
        if (entityIdx < sounds.size() && sounds[entityIdx].has_value()) {
            sounds[entityIdx]->entity = component::Sound_type::KEY;
            sounds[entityIdx]->played = false;
        }
    }
}

void UIInput::handleMouseHover(Registry &registry, size_t entityIdx) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    auto &overlay = *overlays[entityIdx];

    if (overlay.buttons.empty())
        return;

    for (size_t i = 0; i < overlay.buttons.size(); ++i) {
        auto &button = overlay.buttons[i];
        if (isMouseOverButton(button.x, button.y, button.width, button.height)) {
            if (overlay.selectedButtonIndex != static_cast<int>(i)) {
                overlay.selectedButtonIndex = static_cast<int>(i);
            }
            button.isSelected = true;
        } else {
            button.isSelected = false;
        }
    }
}

bool UIInput::isMouseOverButton(float btnX, float btnY, float btnWidth, float btnHeight) {
    auto mousePos = _graphicalLib.getMousePosition();
    float mouseX = static_cast<float>(mousePos.first);
    float mouseY = static_cast<float>(mousePos.second);

    return (mouseX >= btnX && mouseX <= btnX + btnWidth && mouseY >= btnY &&
            mouseY <= btnY + btnHeight);
}

} // namespace system
} // namespace ecs
