/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ShooterBehavior - Moves then stops to shoot
*/

#ifndef SHOOTER_BEHAVIOR_HPP
#define SHOOTER_BEHAVIOR_HPP

#include "IBehavior.hpp"
#include <unordered_map>

namespace rtype {
namespace behavior {

class ShooterBehavior : public IBehavior {
  public:
    ShooterBehavior(float speed, float stopThreshold = 0.7f, float shootCooldown = 2.0f)
        : _speed(speed), _stopThreshold(stopThreshold), _shootCooldown(shootCooldown) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "shooter"; }

  private:
    float _speed;
    float _stopThreshold;
    float _shootCooldown;
    std::unordered_map<size_t, float> _cooldowns;
};

} // namespace behavior
} // namespace rtype

#endif // SHOOTER_BEHAVIOR_HPP
