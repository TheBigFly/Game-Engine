#ifndef COMP_DRAWABLE_HPP
#define COMP_DRAWABLE_HPP

#include <string>

namespace ecs {
    namespace component {

        struct Drawable {
            std::string texturePath;
            int layer = 0;
            int width = 0;
            int height = 0;
            int rect_height = 0;
            int rect_width = 0;
            int left_corner_width = 0;
            int left_corner_height = 0;
            float scale = 1.0f;

            Drawable(const std::string& _texturePath = "",
                     int _layer = 0,
                     int _width = 0,
                     int _height = 0,
                     int _rect_height = 0,
                     int _rect_width = 0,
                     int _left_corner_width = 0,
                     int _left_corner_height = 0,
                     float _scale = 1.0f)
                : texturePath(_texturePath),
                  layer(_layer),
                  width(_width),
                  height(_height),
                  rect_height(_rect_height),
                  rect_width(_rect_width),
                  left_corner_width(_left_corner_width),
                  left_corner_height(_left_corner_height),
                  scale(_scale) {}
        };
    }
}
#endif