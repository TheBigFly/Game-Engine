#ifndef COMP_DAMAGE_HPP
#define COMP_DAMAGE_HPP

#include <cstdint>

namespace ecs {
    namespace component {

        struct Damage {
            int32_t amount;

            Damage(int32_t _amount = 10)
                : amount(_amount) {}
        };

    }
}

#endif