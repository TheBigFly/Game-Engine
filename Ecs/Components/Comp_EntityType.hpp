#ifndef COMP_ENTITY_TYPE_HPP
#define COMP_ENTITY_TYPE_HPP

#include "../../Network/Protocol/PayloadTypes.hpp"

namespace ecs {
    namespace component {

        struct EntityTypeComp {
            network::payload::EntityType type;

            EntityTypeComp(network::payload::EntityType _type = network::payload::EntityType::PLAYER)
                : type(_type) {}
        };

    }
}

#endif