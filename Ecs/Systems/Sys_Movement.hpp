#ifndef SYS_MOVEMENT_HPP
#define SYS_MOVEMENT_HPP

#include "ISystem.hpp"

namespace ecs {
    namespace system {
        class Movement : public ISystem {
            public:
                void tick_run(Registry &registry) override;
                void setDeltaTime(float dt) { _deltaTime = dt; }
            private:
                float _deltaTime = 0.016f;
        };
    }
}
#endif