#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Extrapolation.hpp"
#include <gtest/gtest.h>

using namespace ecs::system;

class ExtrapolationTest : public ::testing::Test {
  protected:
    Registry registry;
    Extrapolation extrapolationSystem;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Velocity>();
    }
};
/*
TEST_F(ExtrapolationTest, PredictPosition_WithDeltaTime) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{10.0f, 10.0f});
    registry.add_component(e, ecs::component::Velocity{100.0f, 0.0f});

    float dt = 0.5f;
    extrapolationSystem.setDeltaTime(dt);
    extrapolationSystem.tick_run(registry);

    auto& pos = registry.get_components<ecs::component::Position>()[e];
    EXPECT_FLOAT_EQ(pos->x, 60.0f);
    EXPECT_FLOAT_EQ(pos->y, 10.0f);
}

TEST_F(ExtrapolationTest, NoVelocity_NoMovement) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{10.0f, 10.0f});
    registry.add_component(e, ecs::component::Velocity{0.0f, 0.0f});

    extrapolationSystem.setDeltaTime(1.0f);
    extrapolationSystem.tick_run(registry);

    auto& pos = registry.get_components<ecs::component::Position>()[e];
    EXPECT_FLOAT_EQ(pos->x, 10.0f);
}*/