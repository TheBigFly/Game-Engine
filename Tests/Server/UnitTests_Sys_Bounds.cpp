#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/Sys_Bounds.hpp"
#include <gtest/gtest.h>

namespace rtype {
namespace config {
constexpr float SCREEN_WIDTH = 800.0f;
constexpr float SCREEN_HEIGHT = 600.0f;
constexpr float PLAYER_WIDTH = 50.0f;
constexpr float PLAYER_HEIGHT = 15.0f;
constexpr float BOUND_LEFT = -100.0f;
constexpr float BOUND_RIGHT = 900.0f;
constexpr float BOUND_TOP = -100.0f;
constexpr float BOUND_BOTTOM = 700.0f;
} // namespace config
} // namespace rtype

class BoundsTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::Bounds boundsSystem;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::NetworkId>();
        registry.register_component<ecs::component::EntityTypeComp>();
    }
};

TEST_F(BoundsTest, PlayerClamping) {
    auto entity = registry.spawn_entity();
    registry.add_component(entity, ecs::component::Position{-500.0f, 1000.0f}); // Hors limites
    registry.add_component(entity, ecs::component::NetworkId{1});
    registry.add_component(entity,
                           ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});

    boundsSystem.tick_run(registry);

    auto &pos = registry.get_components<ecs::component::Position>()[entity];

    EXPECT_FLOAT_EQ(pos->x, 0.0f);
    EXPECT_FLOAT_EQ(pos->y, rtype::config::SCREEN_HEIGHT - rtype::config::PLAYER_HEIGHT);
}

TEST_F(BoundsTest, EnemyOutOfBounds) {
    auto entity = registry.spawn_entity();
    registry.add_component(entity, ecs::component::Position{-200.0f, 0.0f});
    registry.add_component(entity, ecs::component::NetworkId{2});
    registry.add_component(
        entity, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BASIC});

    bool callbackCalled = false;
    boundsSystem.setOutOfBoundsCallback([&](uint32_t id) {
        if (id == 2)
            callbackCalled = true;
    });

    boundsSystem.tick_run(registry);

    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(boundsSystem.getOutOfBoundsEntities().size(), 1);
    EXPECT_EQ(boundsSystem.getOutOfBoundsEntities()[0], 2);
}

TEST_F(BoundsTest, BossIgnored) {
    auto entity = registry.spawn_entity();
    registry.add_component(entity, ecs::component::Position{-200.0f, 0.0f});
    registry.add_component(entity, ecs::component::NetworkId{3});
    registry.add_component(
        entity, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BOSS});

    boundsSystem.tick_run(registry);

    EXPECT_TRUE(boundsSystem.getOutOfBoundsEntities().empty());
}