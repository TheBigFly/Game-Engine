#ifndef COMP_FIRECOOLDOWN_HPP
#define COMP_FIRECOOLDOWN_HPP

namespace ecs {
namespace component {

struct FireCooldown {
    float current = 0.0f;
    float rate = 0.25f;

    FireCooldown() = default;
    FireCooldown(float _rate) : current(0.0f), rate(_rate) {}

    bool canFire() const { return current <= 0.0f; }

    void reset() { current = rate; }

    void update(float deltaTime) {
        if (current > 0.0f)
            current -= deltaTime;
    }
};

} // namespace component
} // namespace ecs

#endif
