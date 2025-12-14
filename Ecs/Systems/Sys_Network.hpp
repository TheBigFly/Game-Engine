#ifndef SYS_NETWORK_HPP
#define SYS_NETWORK_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Network : public ISystem {
            public:
                void tick_run(Registry &registry) override;
        };
    }
}
#endif