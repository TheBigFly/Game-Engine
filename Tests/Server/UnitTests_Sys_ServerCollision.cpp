#include "../../Lib/Ecs/Components/Comp_Collision.hpp"
#include "../../Lib/Ecs/Components/Comp_Damage.hpp"
#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Owner.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/Sys_ServerCollision.hpp"
#include <gtest/gtest.h>

namespace rtype {
namespace config {
constexpr float PLAYER_WIDTH = 50.0f;
constexpr float PLAYER_HEIGHT = 50.0f;
constexpr float MISSILE_WIDTH = 10.0f;
constexpr float MISSILE_HEIGHT = 5.0f;
constexpr float ENEMY_BASIC_WIDTH = 40.0f;
constexpr float ENEMY_BASIC_HEIGHT = 40.0f;
constexpr float ENEMY_FAST_HEIGHT = 30.0f;
constexpr float ENEMY_TANK_WIDTH = 60.0f;
constexpr float ENEMY_TANK_HEIGHT = 60.0f;
constexpr float ENEMY_BOSS_WIDTH = 200.0f;
constexpr float ENEMY_BOSS_HEIGHT = 200.0f;
constexpr float POWERUP_WIDTH = 20.0f;
constexpr float POWERUP_HEIGHT = 20.0f;
constexpr float WALL_WIDTH = 50.0f;
constexpr float WALL_HEIGHT = 200.0f;

constexpr int32_t MISSILE_DAMAGE = 10;
constexpr int32_t ENEMY_MISSILE_DAMAGE = 10;
} // namespace config
} // namespace rtype

class ServerCollisionTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::ServerCollision collisionSystem;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::NetworkId>();
        registry.register_component<ecs::component::EntityTypeComp>();
        registry.register_component<ecs::component::Owner>();
        registry.register_component<ecs::component::Damage>();
        registry.register_component<ecs::component::Collision>();
    }

    void spawnEntity(float x, float y, network::payload::EntityType type, uint32_t netId) {
        auto e = registry.spawn_entity();
        registry.add_component(e, ecs::component::Position{x, y});
        registry.add_component(e, ecs::component::NetworkId{netId});
        registry.add_component(e, ecs::component::EntityTypeComp{type});
    }
};

TEST_F(ServerCollisionTest, Collision_MissileHitEnemy) {
    spawnEntity(100, 100, network::payload::EntityType::ENEMY_BASIC, 10);
    spawnEntity(110, 110, network::payload::EntityType::PLAYER_MISSILE, 20);

    collisionSystem.tick_run(registry);

    const auto &collisions = collisionSystem.getCollisions();
    EXPECT_EQ(collisions.size(), 1);
    auto col = collisions[0];
    EXPECT_TRUE((col.entityA_netId == 10 && col.entityB_netId == 20) ||
                (col.entityA_netId == 20 && col.entityB_netId == 10));
    EXPECT_TRUE(col.destroyA || col.destroyB);
}

TEST_F(ServerCollisionTest, NoCollision_TooFar) {
    spawnEntity(100, 100, network::payload::EntityType::ENEMY_BASIC, 10);
    spawnEntity(500, 500, network::payload::EntityType::PLAYER_MISSILE, 20);

    collisionSystem.tick_run(registry);

    EXPECT_TRUE(collisionSystem.getCollisions().empty());
}

TEST_F(ServerCollisionTest, NoCollision_EnemyVsEnemy) {
    spawnEntity(100, 100, network::payload::EntityType::ENEMY_BASIC, 10);
    spawnEntity(100, 100, network::payload::EntityType::ENEMY_TANK, 11);

    collisionSystem.tick_run(registry);

    EXPECT_TRUE(collisionSystem.getCollisions().empty());
}

TEST_F(ServerCollisionTest, Collision_PlayerHitByEnemy) {
    spawnEntity(100, 100, network::payload::EntityType::PLAYER, 1);
    spawnEntity(100, 100, network::payload::EntityType::ENEMY_BASIC, 10);

    collisionSystem.tick_run(registry);

    EXPECT_EQ(collisionSystem.getCollisions().size(), 1);
}

TEST_F(ServerCollisionTest, Collision_PlayerVsWall) {
    spawnEntity(100, 100, network::payload::EntityType::PLAYER, 1);
    spawnEntity(100, 100, network::payload::EntityType::WALL, 99);

    collisionSystem.tick_run(registry);

    EXPECT_EQ(collisionSystem.getCollisions().size(), 1);
}