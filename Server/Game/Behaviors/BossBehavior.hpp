/*
** EPITECH PROJECT, 2025
** RType
** File description:
** BossBehavior - Complex boss movement and attack pattern
*/

#ifndef BOSS_BEHAVIOR_HPP
#define BOSS_BEHAVIOR_HPP

#include "IBehavior.hpp"
#include <unordered_map>

namespace rtype {
namespace behavior {

class BossBehavior : public IBehavior {
  public:
    BossBehavior(float entrySpeed = -50.0f, float stopThreshold = 0.75f,
                 float shootCooldown = 1.0f, float verticalAmplitude = 80.0f)
        : _entrySpeed(entrySpeed), _stopThreshold(stopThreshold), _shootCooldown(shootCooldown),
          _verticalAmplitude(verticalAmplitude) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "boss"; }

  private:
    float _entrySpeed;
    float _stopThreshold;
    float _shootCooldown;
    float _verticalAmplitude;

    std::unordered_map<size_t, float> _phases;
    std::unordered_map<size_t, float> _cooldowns;
};

} // namespace behavior
} // namespace rtype

#endif // BOSS_BEHAVIOR_HPP
