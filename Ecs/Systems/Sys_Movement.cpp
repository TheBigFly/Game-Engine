#include "Sys_Movement.hpp"
#include "../Registry/Registry.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Velocity.hpp"

namespace ecs {
    namespace system {
        void Movement::tick_run(Registry &registry) {
            auto &positions = registry.get_components<component::Position>();
            auto &velocities = registry.get_components<component::Velocity>();

            for (size_t i = 0; i < positions.size() && i < velocities.size(); i++) {
                auto &pos_opt = positions[i];
                auto &vel_opt = velocities[i];

                if (pos_opt && vel_opt) {
                    pos_opt->x += vel_opt->x * _deltaTime;
                    pos_opt->y += vel_opt->y * _deltaTime;
                }
            }
        }
    }
}