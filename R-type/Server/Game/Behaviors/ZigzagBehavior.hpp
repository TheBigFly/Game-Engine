/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ZigzagBehavior - Sinusoidal movement pattern
*/

#ifndef ZIGZAG_BEHAVIOR_HPP
#define ZIGZAG_BEHAVIOR_HPP

#include "IBehavior.hpp"
#include <unordered_map>

namespace rtype {
namespace behavior {

class ZigzagBehavior : public IBehavior {
  public:
    ZigzagBehavior(float speed, float amplitude = 150.0f, float frequency = 3.0f)
        : _speed(speed), _amplitude(amplitude), _frequency(frequency) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "zigzag"; }

  private:
    float _speed;
    float _amplitude;
    float _frequency;
    std::unordered_map<size_t, float> _phases;
};

} // namespace behavior
} // namespace rtype

#endif // ZIGZAG_BEHAVIOR_HPP
