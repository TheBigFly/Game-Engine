#include "Sys_Input.hpp"
#include "../Registry/Registry.hpp"
#include "../Components/Comp_Controllable.hpp"
#include "../Components/Comp_Velocity.hpp"

namespace ecs {
    namespace system {
        void Input::tick_run(Registry &registry) {
            auto &controllables = registry.get_components<component::Controllable>();
            auto &velocities = registry.get_components<component::Velocity>();

            const float speed = 5.0f;

            for (size_t i = 0; i < controllables.size() && i < velocities.size(); i++) {
                auto &ctrl_opt = controllables[i];
                auto &vel_opt = velocities[i];

                if (ctrl_opt && vel_opt) {
                    vel_opt->x = 0.0f;
                    vel_opt->y = 0.0f;

                    if (ctrl_opt->moveUp) {
                        vel_opt->y = -speed;
                    }
                    if (ctrl_opt->moveDown) {
                        vel_opt->y = speed;
                    }
                    if (ctrl_opt->moveLeft) {
                        vel_opt->x = -speed;
                    }
                    if (ctrl_opt->moveRight) {
                        vel_opt->x = speed;
                    }
                }
            }
        }
    }
}