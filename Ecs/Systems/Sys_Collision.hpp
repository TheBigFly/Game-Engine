#ifndef SYS_COLLISION_HPP
#define SYS_COLLISION_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Collision : public ISystem {
            public:
                void tick_run()(Registry &registry) override;
        };
    }
}
#endif