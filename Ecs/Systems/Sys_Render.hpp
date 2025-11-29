#ifndef SYS_RENDER_HPP
#define SYS_RENDER_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Render : public ISystem {
            public:
                void operator()(Registry &registry, size_t entity) override;
        };
    }
}
#endif