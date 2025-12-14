#ifndef COMP_POSITION_HPP
#define COMP_POSITION_HPP

namespace ecs {
    namespace component {

        struct Position {
            float x;
            float y;

            Position(float _x = 0.0f, float _y = 0.0f) 
                : x(_x), y(_y) {}
        };

    }
}
#endif