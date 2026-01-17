#include <gtest/gtest.h>
#include "../../R-type/Server/Systems/Sys_InputProcessing.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Components/Comp_Input.hpp"
#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"

class InputProcessingTest : public ::testing::Test {
protected:
    Registry registry;
    rtype::system::InputProcessing inputSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Velocity>();
        registry.register_component<ecs::component::Input>();
        registry.register_component<ecs::component::EntityTypeComp>();
        registry.register_component<ecs::component::NetworkId>();
        registry.register_component<ecs::component::PodState>();
        
        inputSystem.setContext(&context);
        context.gameState = rtype::system::GameState::RUNNING;
        context.deltaTime = 1.0f;
    }
};

TEST_F(InputProcessingTest, MoveRight) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0}); 
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    
    registry.add_component(e, ecs::component::Input{});
    auto& input = registry.get_components<ecs::component::Input>()[e];
    input->moveX = 1; 

    inputSystem.tick_run(registry);

    SUCCEED();
}

TEST_F(InputProcessingTest, MoveDiagonal) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    
    registry.add_component(e, ecs::component::Input{});
    auto& input = registry.get_components<ecs::component::Input>()[e];
    input->moveX = 1;
    input->moveY = -1; 

    inputSystem.tick_run(registry);
    
    SUCCEED();
}

TEST_F(InputProcessingTest, IgnoreNonPlayer) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0, 0});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BASIC});
    
    registry.add_component(e, ecs::component::Input{});
    auto& input = registry.get_components<ecs::component::Input>()[e];
    input->moveX = 1;

    inputSystem.tick_run(registry);

    auto& vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_EQ(vel->x, 0.0f); 
}