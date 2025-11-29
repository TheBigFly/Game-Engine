#ifndef COMP_COLLISION_HPP
#define COMP_COLLISION_HPP

namespace ecs {
    namespace component {

        struct Collision {
            float width;
            float height;
            float offsetX;
            float offsetY;

            Collision(float _width = 0.0f, float _height = 0.0f, float _offsetX = 0.0f, float _offsetY = 0.0f)
                : width(_width), height(_height), offsetX(_offsetX), offsetY(_offsetY) {}
        };
    }
}
#endif