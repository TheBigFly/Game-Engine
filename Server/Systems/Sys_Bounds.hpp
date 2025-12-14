#ifndef SYS_BOUNDS_HPP
#define SYS_BOUNDS_HPP

#include "../../Ecs/Systems/ISystem.hpp"
#include <functional>
#include <vector>
#include <cstdint>

namespace rtype {
    namespace system {

        using OutOfBoundsCallback = std::function<void(uint32_t networkId)>;

        class Bounds : public ISystem {
        public:
            Bounds() = default;
            ~Bounds() = default;

            void tick_run(Registry& registry) override;

            void setOutOfBoundsCallback(OutOfBoundsCallback callback) { _callback = callback; }

            const std::vector<uint32_t>& getOutOfBoundsEntities() const { return _outOfBounds; }
            void clearOutOfBounds() { _outOfBounds.clear(); }

        private:
            OutOfBoundsCallback _callback;
            std::vector<uint32_t> _outOfBounds;
        };

    }
}

#endif