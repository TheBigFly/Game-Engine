/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Interpolation system - smoothly moves Position toward TargetPosition
*/

#ifndef SYS_INTERPOLATION_HPP
#define SYS_INTERPOLATION_HPP

#include "ISystem.hpp"

namespace ecs {
namespace system {

class Interpolation : public ISystem {
  public:
    void tick_run(Registry &registry) override;
    void setDeltaTime(float dt) { _deltaTime = dt; }
    void setLerpSpeed(float speed) { _lerpSpeed = speed; }

  private:
    float _deltaTime = 0.016f;
    float _lerpSpeed = 24.0f;
};

} // namespace system
} // namespace ecs

#endif // SYS_INTERPOLATION_HPP
