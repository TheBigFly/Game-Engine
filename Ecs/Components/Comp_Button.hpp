#ifndef COMP_BUTTON_HPP
#define COMP_BUTTON_HPP

#include <string>
#include <functional>

namespace ecs {
    namespace component {
        struct Button {
            float width;
            float height;
            bool isHovered = false;
            int buttonId = -1;
            bool isEnabled = true;

            std::string hoverPrefix = "> ";
            std::string hoverSuffix = " <";

            Button(float _width = 300.0f,
                   float _height = 50.0f,
                   int _id = -1)
                : width(_width)
                , height(_height)
                , buttonId(_id)
            {}
        };
    }
}
#endif // COMP_BUTTON_HPP