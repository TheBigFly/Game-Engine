#ifndef SYS_SERVER_COLLISION_HPP
#define SYS_SERVER_COLLISION_HPP

#include "../../Ecs/Systems/ISystem.hpp"
#include "../../Network/Protocol/PayloadTypes.hpp"
#include <functional>
#include <cstdint>
#include <vector>

namespace rtype {
    namespace system {

        struct CollisionEvent {
            uint32_t entityA_netId;
            uint32_t entityB_netId;
            network::payload::EntityType typeA;
            network::payload::EntityType typeB;
            uint32_t ownerA;
            uint32_t ownerB;
            int32_t damageToA;
            int32_t damageToB;
            bool destroyA;
            bool destroyB;
        };

        using CollisionCallback = std::function<void(const CollisionEvent&)>;

        class ServerCollision : public ISystem {
        public:
            ServerCollision() = default;
            ~ServerCollision() = default;

            void tick_run(Registry& registry) override;

            void setCollisionCallback(CollisionCallback callback) { _callback = callback; }

            const std::vector<CollisionEvent>& getCollisions() const { return _collisions; }
            void clearCollisions() { _collisions.clear(); }

        private:
            bool checkAABB(float x1, float y1, float w1, float h1,
                          float x2, float y2, float w2, float h2);

            void getSizeForType(network::payload::EntityType type, float& width, float& height);
            int32_t getDamageForType(network::payload::EntityType type);
            bool shouldCollide(network::payload::EntityType typeA, network::payload::EntityType typeB);
            bool isPlayerProjectile(network::payload::EntityType type);
            bool isEnemyProjectile(network::payload::EntityType type);
            bool isEnemy(network::payload::EntityType type);
            bool isPlayer(network::payload::EntityType type);
            bool isPowerup(network::payload::EntityType type);

            CollisionCallback _callback;
            std::vector<CollisionEvent> _collisions;
        };

    }
}

#endif