#ifndef SYS_SERVER_LIFETIME_HPP
#define SYS_SERVER_LIFETIME_HPP

#include "../../Ecs/Systems/ISystem.hpp"
#include <functional>
#include <vector>
#include <cstdint>

namespace rtype {
    namespace system {

        using LifetimeExpiredCallback = std::function<void(uint32_t networkId)>;

        class ServerLifetime : public ISystem {
        public:
            ServerLifetime() = default;
            ~ServerLifetime() = default;

            void tick_run(Registry& registry) override;

            void setDeltaTime(float dt) { _deltaTime = dt; }
            void setExpiredCallback(LifetimeExpiredCallback callback) { _callback = callback; }

            const std::vector<uint32_t>& getExpiredEntities() const { return _expired; }
            void clearExpired() { _expired.clear(); }

        private:
            float _deltaTime = 0.016f;
            LifetimeExpiredCallback _callback;
            std::vector<uint32_t> _expired;
        };

    }
}

#endif