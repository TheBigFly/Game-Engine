#ifndef SYS_INPUT_HPP
#define SYS_INPUT_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Input : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif