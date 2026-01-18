/*
** EPITECH PROJECT, 2025
** RType
** File description:
** FinalBossBehavior - Complex final boss movement and attack pattern
*/

#ifndef FINAL_BOSS_BEHAVIOR_HPP
#define FINAL_BOSS_BEHAVIOR_HPP

#include "IBehavior.hpp"
#include <unordered_map>

namespace rtype {
namespace behavior {

class FinalBossBehavior : public IBehavior {
  public:
    FinalBossBehavior(float entrySpeed = -40.0f, float stopThreshold = 0.70f,
                      float shootCooldown = 0.8f, float verticalAmplitude = 100.0f)
        : _entrySpeed(entrySpeed), _stopThreshold(stopThreshold), _shootCooldown(shootCooldown),
          _verticalAmplitude(verticalAmplitude) {}

    void update(Registry &registry, size_t entity, uint32_t netId,
                const BehaviorContext &ctx) override;

    const char *getName() const override { return "boss_final"; }

  private:
    float _entrySpeed;
    float _stopThreshold;
    float _shootCooldown;
    float _verticalAmplitude;

    std::unordered_map<size_t, float> _phases;
    std::unordered_map<size_t, float> _cooldowns;
    std::unordered_map<size_t, int> _attackPatterns;
    std::unordered_map<size_t, float> _patternTimers;
};

} // namespace behavior
} // namespace rtype

#endif // FINAL_BOSS_BEHAVIOR_HPP
