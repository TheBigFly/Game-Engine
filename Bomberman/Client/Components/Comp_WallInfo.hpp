/*
** EPITECH PROJECT, 2025
** Bomberman Client
** File description:
** Comp_WallInfo - Wall component
*/

#ifndef COMP_WALL_INFO_HPP_
#define COMP_WALL_INFO_HPP_

#include <cstdint>

namespace bomberman {
namespace component {

struct WallInfo {
    bool isDestructible;

    WallInfo(bool destructible = false) : isDestructible(destructible) {}
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_WALL_INFO_HPP_ */
