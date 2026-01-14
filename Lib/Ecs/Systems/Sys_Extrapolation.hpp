/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Extrapolation system - moves entities based on velocity (for missiles)
*/

#ifndef SYS_EXTRAPOLATION_HPP
#define SYS_EXTRAPOLATION_HPP

#include "ISystem.hpp"

namespace ecs {
namespace system {

class Extrapolation : public ISystem {
  public:
    void tick_run(Registry &registry) override;
    void setDeltaTime(float dt) { _deltaTime = dt; }

  private:
    float _deltaTime = 0.016f;
};

} // namespace system
} // namespace ecs

#endif // SYS_EXTRAPOLATION_HPP
