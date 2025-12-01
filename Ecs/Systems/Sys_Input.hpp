#ifndef SYS_INPUT_HPP
#define SYS_INPUT_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Input : public ISystem {
            public:
                void tick_run()(Registry &registry) override;
        };
    }
}
#endif