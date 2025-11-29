#ifndef SYS_NETWORK_HPP
#define SYS_NETWORK_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Network : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif