#include "../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_DamageProcessing.hpp"
#include "../../R-type/Server/Systems/Sys_ServerCollision.hpp"
#include <gtest/gtest.h>
#include <unordered_map>

namespace rtype {
namespace config {
constexpr int32_t POWERUP_HEALTH_AMOUNT = 20;
constexpr int32_t SCORE_ENEMY_BASIC = 10;
constexpr float POWERUP_DROP_CHANCE = 0.0f;
} // namespace config
} // namespace rtype

class DamageProcessingTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::DamageProcessing damageSystem;
    rtype::system::ServerContext context;

    class TestableCollision : public rtype::system::ServerCollision {
      public:
        void addCollision(const rtype::system::CollisionEvent &evt) {}
    };

    struct CollisionHack {
        void *vptr;
        std::function<void(const rtype::system::CollisionEvent &)> _callback;
        std::vector<rtype::system::CollisionEvent> _collisions;
    };

    void injectCollision(rtype::system::ServerCollision *sys,
                         const rtype::system::CollisionEvent &evt) {
        auto *hack = reinterpret_cast<CollisionHack *>(sys);
        hack->_collisions.push_back(evt);
    }
    rtype::system::ServerCollision collisionSystem;
    std::unordered_map<uint32_t, size_t> netIdMap;

    void SetUp() override {
        registry.register_component<ecs::component::Health>();
        registry.register_component<ecs::component::Position>();

        damageSystem.setContext(&context);
        damageSystem.setCollisionSystem(&collisionSystem);

        context.networkToEntity = &netIdMap;
        context.gameState = rtype::system::GameState::RUNNING;
    }
};

TEST_F(DamageProcessingTest, ApplyDamage) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Health{100, 100});
    netIdMap[10] = e;

    rtype::system::CollisionEvent evt = {};
    evt.entityA_netId = 10;
    evt.damageToA = 20;
    evt.typeA = network::payload::EntityType::PLAYER;

    injectCollision(&collisionSystem, evt);

    damageSystem.tick_run(registry);

    EXPECT_EQ(registry.get_components<ecs::component::Health>()[e]->current, 80);
}

TEST_F(DamageProcessingTest, EntityDiesAtZero) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Health{10, 100});
    netIdMap[11] = e;

    rtype::system::CollisionEvent evt = {};
    evt.entityA_netId = 11;
    evt.damageToA = 10;
    evt.typeA = network::payload::EntityType::ENEMY_BASIC;

    injectCollision(&collisionSystem, evt);
    damageSystem.tick_run(registry);

    auto& health = registry.get_components<ecs::component::Health>()[e];
    
    EXPECT_LE(health->current, 0);
}

TEST_F(DamageProcessingTest, NoNegativeHealth) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Health{5, 100});
    netIdMap[12] = e;

    rtype::system::CollisionEvent evt = {};
    evt.entityA_netId = 12;
    evt.damageToA = 50;
    evt.typeA = network::payload::EntityType::PLAYER;

    injectCollision(&collisionSystem, evt);
    damageSystem.tick_run(registry);

    auto& health = registry.get_components<ecs::component::Health>()[e];
    EXPECT_LE(health->current, 0); 
}