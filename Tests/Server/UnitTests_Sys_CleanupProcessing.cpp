#include "../../Lib/Ecs/Components/Comp_EntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_Bounds.hpp"
#include "../../R-type/Server/Systems/Sys_CleanupProcessing.hpp"
#include "../../R-type/Server/Systems/Sys_ServerLifetime.hpp"
#include <gtest/gtest.h>
#include <vector>

class CleanupProcessingTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::CleanupProcessing cleanupSystem;
    rtype::system::ServerContext context;

    rtype::system::Bounds boundsSystem;
    rtype::system::ServerLifetime lifetimeSystem;

    void SetUp() override {
        cleanupSystem.setContext(&context);
        cleanupSystem.setBoundsSystem(&boundsSystem);
        cleanupSystem.setLifetimeSystem(&lifetimeSystem);
    }
};

TEST_F(CleanupProcessingTest, CleanupOutOfBounds) {
    registry.register_component<ecs::component::Position>();
    registry.register_component<ecs::component::NetworkId>();
    registry.register_component<ecs::component::EntityTypeComp>();

    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{-9999.0f, -9999.0f});
    registry.add_component(e, ecs::component::NetworkId{42});
    registry.add_component(
        e, ecs::component::EntityTypeComp{network::payload::EntityType::ENEMY_BASIC});

    boundsSystem.tick_run(registry);

    cleanupSystem.tick_run(registry);

    EXPECT_EQ(context.entitiesToDestroy.size(), 1);
    EXPECT_EQ(context.entitiesToDestroy[0].networkId, 42);
}