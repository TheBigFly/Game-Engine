/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Comp_UIInput - Component for UI input state tracking
*/

#ifndef COMP_UIINPUT_HPP
#define COMP_UIINPUT_HPP

#include <cstdint>

namespace ecs {
namespace component {

enum class UIAction : uint8_t {
    NONE = 0,
    NAVIGATE_UP,
    NAVIGATE_DOWN,
    NAVIGATE_LEFT,
    NAVIGATE_RIGHT,
    CONFIRM,
    CANCEL
};

struct UIInput {
    UIAction action = UIAction::NONE;
    bool mouseClicked = false;
    float mouseX = 0.0f;
    float mouseY = 0.0f;

    // For tracking which button was clicked by mouse
    int clickedButtonIndex = -1;

    UIInput() = default;
};

} // namespace component
} // namespace ecs

#endif // COMP_UIINPUT_HPP
