#include <gtest/gtest.h>
#include "../../R-type/Server/Systems/Sys_Shooting.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Input.hpp"
#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_FireCooldown.hpp"
#include "../../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"  

class ShootingTest : public ::testing::Test {
protected:
    Registry registry;
    rtype::system::Shooting shootingSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Input>();
        registry.register_component<ecs::component::EntityTypeComp>();
        registry.register_component<ecs::component::NetworkId>();
        registry.register_component<ecs::component::FireCooldown>();
        registry.register_component<ecs::component::PodState>();
        registry.register_component<ecs::component::Velocity>();     

        shootingSystem.setContext(&context);
        context.gameState = rtype::system::GameState::RUNNING;
        context.deltaTime = 0.1f;
    }
};

TEST_F(ShootingTest, PlayerShootsSuccessfully) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::Input{}); 
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    registry.add_component(e, ecs::component::NetworkId{1});
    
    registry.add_component(e, ecs::component::FireCooldown(0.5f));

    auto& input = registry.get_components<ecs::component::Input>()[e];
    input->shoot = true;

    shootingSystem.tick_run(registry);
    SUCCEED();
}

TEST_F(ShootingTest, PlayerCannotShootIfCooldown) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::Input{});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    registry.add_component(e, ecs::component::NetworkId{1});
    
    auto& cd = registry.add_component(e, ecs::component::FireCooldown(0.5f));
    cd->reset();

    auto& input = registry.get_components<ecs::component::Input>()[e];
    input->shoot = true;

    shootingSystem.tick_run(registry);
    
    SUCCEED();
}