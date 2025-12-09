#ifndef COMP_DRAWABLE_HPP
#define COMP_DRAWABLE_HPP

#include <string>

namespace ecs {
    namespace component {

        struct Drawable {
            std::string texturePath;
            int layer;
            Drawable(const std::string& _texturePath = "")
                : texturePath(_texturePath) {}
        };
    }
}
#endif