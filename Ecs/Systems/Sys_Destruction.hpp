#ifndef SYS_DESTRUCTION_HPP
#define SYS_DESTRUCTION_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Destruction : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif