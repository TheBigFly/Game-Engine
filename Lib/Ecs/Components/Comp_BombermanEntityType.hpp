/*
** EPITECH PROJECT, 2025
** R-Type / Bomberman
** File description:
** Comp_BombermanEntityType - Entity type marker for Bomberman
*/

#ifndef COMP_BOMBERMAN_ENTITY_TYPE_HPP
#define COMP_BOMBERMAN_ENTITY_TYPE_HPP

#include "../../Network/Protocol/BombermanPayloads.hpp"

namespace ecs {
namespace component {

struct BombermanEntityType {
    network::bomberman::EntityType type;

    BombermanEntityType(
        network::bomberman::EntityType _type = network::bomberman::EntityType::PLAYER)
        : type(_type) {}
};

} // namespace component
} // namespace ecs

#endif
