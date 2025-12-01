#ifndef SYS_DESTRUCTION_HPP
#define SYS_DESTRUCTION_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Destruction : public ISystem {
            public:
                void tick_run()(Registry &registry) override;
        };
    }
}
#endif