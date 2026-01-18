#ifndef COMP_SOUND_HPP_
#define COMP_SOUND_HPP_
#include <cstdint>

namespace ecs {
namespace component {

enum class Sound_type : uint8_t {
    NONE = 0,
    SHOOT = 10,
    BOMB = 11,
    KEY = 12,
};

struct Sound {
    bool played = false;
    Sound_type entity = Sound_type::NONE;
    Sound(bool _played = false, Sound_type _entity = Sound_type::NONE)
        : played(_played), entity(_entity) {}
};

} // namespace component
} // namespace ecs

#endif
