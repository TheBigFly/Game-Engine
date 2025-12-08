#ifndef COMP_VELOCITY_HPP
#define COMP_VELOCITY_HPP

namespace ecs {
    namespace component {

        struct Velocity {
            float x;
            float y;

            Velocity(float _x = 0.0f, float _y = 0.0f) 
                : x(_x), y(_y) {}
        };

    }
}
#endif