/*
** EPITECH PROJECT, 2025
** RType
** File description:
** LinearBehavior - Simple linear movement
*/

#ifndef LINEAR_BEHAVIOR_HPP
#define LINEAR_BEHAVIOR_HPP

#include "IBehavior.hpp"

namespace rtype {
namespace behavior {

class LinearBehavior : public IBehavior {
  public:
    LinearBehavior(float speed) : _speed(speed) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "linear"; }

  private:
    float _speed;
};

} // namespace behavior
} // namespace rtype

#endif // LINEAR_BEHAVIOR_HPP
