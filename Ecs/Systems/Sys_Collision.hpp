#ifndef SYS_COLLISION_HPP
#define SYS_COLLISION_HPP

#include "ISystem.hpp"
#include "../Registry/Registry.hpp"

namespace ecs {
    namespace system {
        class Collision : public ISystem {
            public:
                void tick_run(Registry &registry) override;
            private:
                bool checkAABB(
                    float x1, float y1, float w1, float h1, float ox1, float oy1,
                    float x2, float y2, float w2, float h2, float ox2, float oy2
                );
                void handleCollision(Registry &registry, size_t e1, size_t e2);
        };
    }
}
#endif