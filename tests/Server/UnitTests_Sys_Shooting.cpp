#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_FireCooldown.hpp"
#include "../../Lib/Ecs/Components/Comp_Input.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_Shooting.hpp"
#include <gtest/gtest.h>

namespace rtype {
namespace config {
constexpr float PLAYER_WIDTH = 32.0f;
constexpr float PLAYER_HEIGHT = 16.0f;
constexpr float MISSILE_HEIGHT = 8.0f;
} // namespace config
} // namespace rtype

class ShootingTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::Shooting shootingSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        registry.register_component<ecs::component::Input>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::EntityTypeComp>();
        registry.register_component<ecs::component::NetworkId>();
        registry.register_component<ecs::component::FireCooldown>();
        shootingSystem.setContext(&context);
        context.gameState = rtype::system::GameState::RUNNING;
        context.deltaTime = 0.1f;
    }
};

TEST_F(ShootingTest, PlayerShootsSuccessfully) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Input{0, 0, true, 0});
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    registry.add_component(e, ecs::component::NetworkId{1});
    registry.add_component(e, ecs::component::FireCooldown{0.5f});

    shootingSystem.tick_run(registry);

    const auto &requests = shootingSystem.getMissileRequests();
    EXPECT_EQ(requests.size(), 1);
    EXPECT_EQ(requests[0].ownerNetworkId, 1);
    auto &cd = registry.get_components<ecs::component::FireCooldown>()[e];
}

TEST_F(ShootingTest, PlayerCannotShootIfCooldown) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Input{0, 0, true, 0});
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    registry.add_component(e, ecs::component::NetworkId{1});
    registry.add_component(e, ecs::component::FireCooldown{0.5f});
    auto &cd = registry.get_components<ecs::component::FireCooldown>()[e];
    cd->current = 0.5f;

    shootingSystem.tick_run(registry);

    EXPECT_TRUE(shootingSystem.getMissileRequests().empty());
}