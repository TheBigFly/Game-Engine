#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Game/Behaviors/BehaviorRegistry.hpp"
#include "../../R-type/Server/Game/EnemyConfig.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_EnemyAI.hpp"
#include <gtest/gtest.h>

class EnemyAITest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::EnemyAI *aiSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        aiSystem = new rtype::system::EnemyAI(12345);
        aiSystem->setContext(&context);

        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Velocity>();
        registry.register_component<ecs::component::EntityTypeComp>();
        registry.register_component<ecs::component::NetworkId>();

        context.deltaTime = 0.1f;
    }

    void TearDown() override { delete aiSystem; }
};

TEST_F(EnemyAITest, IgnoresPlayer) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    aiSystem->tick_run(registry);

    SUCCEED();
}

TEST_F(EnemyAITest, ProcessBasicEnemy) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{100, 100});
    registry.add_component(e, ecs::component::Velocity{0, 0});
    registry.add_component(
        e, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BASIC});
    registry.add_component(e, ecs::component::NetworkId{1});

    aiSystem->tick_run(registry);

    auto &vel = registry.get_components<ecs::component::Velocity>()[e];
}