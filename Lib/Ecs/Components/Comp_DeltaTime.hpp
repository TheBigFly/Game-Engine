/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Comp_DeltaTime - Delta time component for ECS
*/

#ifndef COMP_DELTATIME_HPP
#define COMP_DELTATIME_HPP

namespace ecs {
namespace component {

struct DeltaTime {
    float value = 0.0f;

    DeltaTime() = default;
    explicit DeltaTime(float dt) : value(dt) {}
};

} // namespace component
} // namespace ecs
#endif // COMP_DELTATIME_HPP