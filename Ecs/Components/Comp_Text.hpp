/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** Comp_Text
*/

#ifndef COMP_TEXT_HPP_
#define COMP_TEXT_HPP_

#include <string>

namespace ecs {
    namespace component {

        struct Text {
            std::string content;
            int size;
            int layer;
            float scale;
            Text(const std::string& text = "", int font_size = 30, float text_scale = 1.0f)
                : content(text), size(font_size), scale(text_scale) {}
        };

    }
}

#endif