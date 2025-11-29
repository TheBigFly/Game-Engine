#ifndef SYS_COLLISION_HPP
#define SYS_COLLISION_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Collision : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif