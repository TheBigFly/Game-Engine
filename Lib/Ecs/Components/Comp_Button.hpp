/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Comp_Button - Button component for UI interactions
*/

#ifndef COMP_BUTTON_HPP
#define COMP_BUTTON_HPP

#include <string>

namespace ecs {
namespace component {

struct Button {
    float width;
    float height;
    int buttonId = -1;
    bool isEnabled = true;

    bool isHovered = false;
    bool wasClicked = false;

    std::string hoverPrefix = "> ";
    std::string hoverSuffix = " <";

    Button(float _width = 300.0f, float _height = 50.0f, int _id = -1)
        : width(_width), height(_height), buttonId(_id) {}
};

} // namespace component
} // namespace ecs
#endif // COMP_BUTTON_HPP