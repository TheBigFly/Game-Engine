#ifndef SYS_MOVEMENT_HPP
#define SYS_MOVEMENT_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Movement : public ISystem {
            public:
                void tick_run()(Registry &registry) override;
        };
    }
}
#endif