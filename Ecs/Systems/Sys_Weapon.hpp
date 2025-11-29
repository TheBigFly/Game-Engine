#ifndef SYS_WEAPON_HPP
#define SYS_WEAPON_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Weapon : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif