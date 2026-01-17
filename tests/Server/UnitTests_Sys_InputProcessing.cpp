#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_Input.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_InputProcessing.hpp"
#include <gtest/gtest.h>

class InputProcessingTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::InputProcessing inputSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        registry.register_component<ecs::component::Input>();
        registry.register_component<ecs::component::Velocity>();
        registry.register_component<ecs::component::EntityTypeComp>();

        inputSystem.setContext(&context);
        inputSystem.setPlayerSpeed(200.0f);
        context.gameState = rtype::system::GameState::RUNNING;
    }
};

TEST_F(InputProcessingTest, MoveRight) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Input{1, 0, false, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});

    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, 200.0f); // 1 * 200
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}

TEST_F(InputProcessingTest, MoveDiagonal) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Input{-1, 1, false, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});

    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, -200.0f);
    EXPECT_FLOAT_EQ(vel->y, 200.0f);
}

TEST_F(InputProcessingTest, IgnoreNonPlayer) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Input{1, 0, false, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(
        e, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BASIC});

    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, 0.0f);
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}