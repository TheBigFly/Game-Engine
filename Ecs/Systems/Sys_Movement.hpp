#ifndef SYS_MOVEMENT_HPP
#define SYS_MOVEMENT_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Movement : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif