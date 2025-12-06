#ifndef COMP_NETWORKID_HPP
#define COMP_NETWORKID_HPP

#include <cstdint>

namespace ecs {
    namespace component {

        struct NetworkId {
            uint32_t id;

            NetworkId(uint32_t _id = 0)
                : id(_id) {}
        };

    }
}

#endif