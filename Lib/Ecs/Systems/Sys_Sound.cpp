#include "Sys_Sound.hpp"
#include "../../Graphical/GraphicalLibrary.hpp"
#include "../Components/Comp_Sound.hpp"
#include "../Registry/Registry.hpp"
#include <iostream>
#include <map>
#include <vector>

namespace ecs {
namespace system {

Sound::Sound(graphical_rtype::GraphicalLibrary &graphLib) : _graphicalLib(graphLib) {}

void Sound::tick_run(Registry &registry) {
    auto &sounds = registry.get_components<component::Sound>();
    size_t max_size = sounds.size();

    for (size_t i = 0; i < max_size; ++i) {
        auto &sounds_opt = sounds[i];
        if (!sounds_opt.has_value()) {
            continue;
        }
        if (sounds_opt->entity == component::EntityType::PLAYER_LASER &&
            sounds_opt->played == false) {
            _graphicalLib.playShoot();
            sounds_opt->played = true;
        }
    }
}

} // namespace system
} // namespace ecs