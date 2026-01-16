/*
** EPITECH PROJECT, 2026
** R-TYPE
** File description:
** PodBehavior
*/

#ifndef PODBEHAVIOR_HPP_
#define PODBEHAVIOR_HPP_

#include "IBehavior.hpp"
#include <unordered_map>

namespace rtype {
namespace behavior {

class PodBehavior : public IBehavior {
  public:
    PodBehavior(float speed, float stopThreshold = 0.7f, float shootCooldown = 0.50f)
        : _speed(speed), _stopThreshold(stopThreshold), _shootCooldown(shootCooldown) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "pod"; }

  private:
    float _speed;
    float _stopThreshold;
    float _shootCooldown;
    std::unordered_map<size_t, float> _cooldowns;
};

} // namespace behavior
} // namespace rtype

#endif /* !PODBEHAVIOR_HPP_ */
