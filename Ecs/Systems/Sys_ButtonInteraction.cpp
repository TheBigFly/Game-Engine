/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_ButtonInteraction - Button interaction system implementation
*/

#include "Sys_ButtonInteraction.hpp"

namespace ecs {
namespace system {

ButtonInteraction::ButtonInteraction(graphical_rtype::GraphicalLibrary &graphical)
    : _graphical(graphical), _previousMouseState(false) {}

void ButtonInteraction::tick_run(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();
    auto &positions = registry.get_components<component::Position>();

    bool currentMouseState = _graphical.isMouseButtonPressed(0);
    bool mouseJustPressed = currentMouseState && !_previousMouseState;
    _previousMouseState = currentMouseState;

    for (size_t i = 0; i < buttons.size() && i < positions.size(); i++) {
        if (!buttons[i] || !positions[i])
            continue;

        auto &button = *buttons[i];
        auto &pos = *positions[i];

        if (!button.isEnabled) {
            button.isHovered = false;
            button.wasClicked = false;
            continue;
        }

        bool isHovered = isMouseOverButton(pos.x, pos.y, button.width, button.height);
        button.isHovered = isHovered;

        if (isHovered && mouseJustPressed) {
            button.wasClicked = true;
        }
    }
}

bool ButtonInteraction::isMouseOverButton(float x, float y, float width, float height) {
    auto mousePos = _graphical.getMousePosition();
    return (mousePos.first >= x && mousePos.first <= x + width && mousePos.second >= y &&
            mousePos.second <= y + height);
}
} // namespace system
} // namespace ecs