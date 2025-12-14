#ifndef SYS_RENDER_HPP
#define SYS_RENDER_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Render : public ISystem {
            public:
                void tick_run(Registry &registry) override;
        };
    }
}
#endif