#include <gtest/gtest.h>
#include <utility>
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Systems/Sys_Scrolling.hpp"

class ScrollingSystemTest : public ::testing::Test {
protected:
    Registry registry;
    ecs::system::Scrolling scrollingSystem;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Scrolling>();
    }
};

TEST_F(ScrollingSystemTest, MoveBasedOnSpeedAndDeltaTime) {
    auto e = registry.spawn_entity();
    
    registry.add_component(e, ecs::component::Position{100.0f, 100.0f});
    
    ecs::component::Scrolling scroll;
    scroll.speedX = -100.0f;
    scroll.speedY = 50.0f;
    scroll.resetThreshold = -9999.0f;
    scroll.resetOffset = 0.0f;
    
    registry.add_component(e, std::move(scroll));

    scrollingSystem.setDeltaTime(0.5f);
    scrollingSystem.tick_run(registry);

    auto& pos = registry.get_components<ecs::component::Position>()[e];
    EXPECT_FLOAT_EQ(pos->x, 50.0f);
    EXPECT_FLOAT_EQ(pos->y, 125.0f);
}

TEST_F(ScrollingSystemTest, TriggerResetWhenOutOfBounds) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{10.0f, 0.0f});
    
    ecs::component::Scrolling scroll;
    scroll.speedX = -100.0f;
    scroll.speedY = 0.0f;
    scroll.resetThreshold = 0.0f;
    scroll.resetOffset = 200.0f;
    
    registry.add_component(e, std::move(scroll));
    
    scrollingSystem.setDeltaTime(0.2f);
    scrollingSystem.tick_run(registry);

    auto& pos = registry.get_components<ecs::component::Position>()[e];
    
    EXPECT_FLOAT_EQ(pos->x, 190.0f);
}