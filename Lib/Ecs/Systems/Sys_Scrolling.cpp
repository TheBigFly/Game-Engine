#include "Sys_Scrolling.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Scrolling.hpp"
#include "../Registry/Registry.hpp"

namespace ecs {
namespace system {

void Scrolling::tick_run(Registry &registry) {
    auto &positions = registry.get_components<component::Position>();
    auto &scrollings = registry.get_components<component::Scrolling>();

    size_t max_size = std::min(positions.size(), scrollings.size());

    for (size_t i = 0; i < max_size; i++) {
        auto &pos_opt = positions[i];
        auto &scroll_opt = scrollings[i];

        if (pos_opt && scroll_opt) {
            pos_opt->x += scroll_opt->speedX * _deltaTime;
            pos_opt->y += scroll_opt->speedY * _deltaTime;

            if (pos_opt->x <= scroll_opt->resetThreshold) {
                pos_opt->x += scroll_opt->resetOffset;
            }
        }
    }
}

} // namespace system
} // namespace ecs
