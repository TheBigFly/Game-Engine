#include "../../Lib/Ecs/Components/Comp_Controllable.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Input.hpp"
#include <cstddef>
#include <gtest/gtest.h>

using namespace ecs;

class InputSystemTest : public ::testing::Test {
  protected:
    Registry registry;
    system::Input inputSystem;
    std::size_t entity;

    void SetUp() override {
        registry.register_component<component::Controllable>();
        registry.register_component<component::Velocity>();

        entity = registry.spawn_entity();

        registry.add_component(entity, component::Controllable{});
        registry.add_component(entity, component::Velocity{0, 0});
    }
};

TEST_F(InputSystemTest, IdleState) {
    auto &ctrl = registry.get_components<component::Controllable>()[entity];
    ctrl->moveUp = false;
    ctrl->moveDown = false;
    ctrl->moveLeft = false;
    ctrl->moveRight = false;

    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, 0.0f);
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}

TEST_F(InputSystemTest, MoveUp) {
    registry.get_components<component::Controllable>()[entity]->moveUp = true;
    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, 0.0f);
    EXPECT_FLOAT_EQ(vel->y, -5.0f);
}

TEST_F(InputSystemTest, MoveDown) {
    registry.get_components<component::Controllable>()[entity]->moveDown = true;
    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, 0.0f);
    EXPECT_FLOAT_EQ(vel->y, 5.0f);
}

TEST_F(InputSystemTest, MoveLeft) {
    registry.get_components<component::Controllable>()[entity]->moveLeft = true;
    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, -5.0f);
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}

TEST_F(InputSystemTest, MoveRight) {
    registry.get_components<component::Controllable>()[entity]->moveRight = true;
    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, 5.0f);
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}

TEST_F(InputSystemTest, DiagonalMovement) {
    auto &ctrl = registry.get_components<component::Controllable>()[entity];
    ctrl->moveUp = true;
    ctrl->moveRight = true;

    inputSystem.tick_run(registry);

    auto &vel = registry.get_components<component::Velocity>()[entity];
    EXPECT_FLOAT_EQ(vel->x, 5.0f);
    EXPECT_FLOAT_EQ(vel->y, -5.0f);
}

TEST_F(InputSystemTest, MissingComponentsIgnored) {
    auto badEntity = registry.spawn_entity();
    registry.add_component(badEntity, component::Controllable{});
    EXPECT_NO_THROW(inputSystem.tick_run(registry));
}