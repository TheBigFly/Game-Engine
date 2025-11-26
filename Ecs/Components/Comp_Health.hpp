#ifndef COMP_HEALTH_HPP
#define COMP_HEALTH_HPP

namespace ecs {
    namespace component {

        struct Health {
            int current;
            int max;

            Health(int amount = 100) 
                : current(amount), max(amount) {}

            Health(int _current, int _max) 
                : current(_current), max(_max) {}
        };
    }
}
#endif