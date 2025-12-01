#ifndef SYS_WEAPON_HPP
#define SYS_WEAPON_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Weapon : public ISystem {
            public:
                void tick_run(Registry &registry) override;
        };
    }
}
#endif