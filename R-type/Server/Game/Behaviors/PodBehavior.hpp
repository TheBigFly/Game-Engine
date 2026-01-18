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
    PodBehavior(float speed, float shootCooldown = 0.50f, float attachOffsetX = 40.0f)
        : _speed(speed), _shootCooldown(shootCooldown), _attachOffsetX(attachOffsetX) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "pod"; }

  private:
    void updateFreeState(Registry &registry, size_t entity, uint32_t netId,
                         const BehaviorContext &ctx);
    void updateCollectedState(Registry &registry, size_t entity, uint32_t netId,
                              const BehaviorContext &ctx);
    void updateAttachedState(Registry &registry, size_t entity, uint32_t netId,
                             const BehaviorContext &ctx);

    size_t findOwnerEntity(Registry &registry, uint32_t ownerNetId);

    float _speed;
    float _shootCooldown;
    float _attachOffsetX;
    std::unordered_map<size_t, float> _cooldowns;
    std::unordered_map<size_t, float> _verticalDirection;
    std::unordered_map<size_t, float> _directionChangeTimer;
    std::unordered_map<size_t, float> _oscillationTimer;
};

} // namespace behavior
} // namespace rtype

#endif /* !PODBEHAVIOR_HPP_ */
