#ifndef COMP_DESTRUCTIBLE_HPP
#define COMP_DESTRUCTIBLE_HPP

namespace ecs {
    namespace component {

        struct Destructible {
            bool isAlive;

            Destructible(bool _isAlive = true)
                : isAlive(_isAlive) {}
        };
    }
}
#endif