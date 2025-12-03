#ifndef SYS_DEATH_HPP
#define SYS_DEATH_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Death : public ISystem {
            public:
                void tick_run(Registry &registry) override;
        };
    }
}
#endif