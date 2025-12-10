#ifndef COMP_OWNER_HPP
#define COMP_OWNER_HPP

#include <cstdint>

namespace ecs {
    namespace component {

        struct Owner {
            uint32_t networkId;

            Owner(uint32_t _networkId = 0)
                : networkId(_networkId) {}
        };

    }
}

#endif