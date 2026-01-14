/*
** EPITECH PROJECT, 2025
** RType
** File description:
** TargetPosition component for client-side interpolation
*/

#ifndef COMP_TARGET_POSITION_HPP
#define COMP_TARGET_POSITION_HPP

namespace ecs {
namespace component {

struct TargetPosition {
    float x;
    float y;

    TargetPosition(float _x = 0.0f, float _y = 0.0f) : x(_x), y(_y) {}
};

} // namespace component
} // namespace ecs
#endif
