#ifndef COMP_LIFETIME_HPP
#define COMP_LIFETIME_HPP

namespace ecs {
    namespace component {

        struct Lifetime {
            float duration;
            float elapsed;

            Lifetime(float _duration = 0.0f, float _elapsed = 0.0f)
                : duration(_duration), elapsed(_elapsed) {}
        };
    }
}
#endif