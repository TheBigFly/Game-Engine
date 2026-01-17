#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_NetworkSync.hpp"
#include <gtest/gtest.h>
#include <vector>

class NetworkSyncTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::NetworkSync syncSystem;
    rtype::system::ServerContext context;

    std::vector<std::vector<network::payload::WorldUpdateEntry>> sentPackets;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Velocity>();
        registry.register_component<ecs::component::NetworkId>();

        syncSystem.setContext(&context);
        context.gameState = rtype::system::GameState::RUNNING;
        context.deltaTime = 0.1f;

        context.broadcastWorldUpdate =
            [this](const std::vector<network::payload::WorldUpdateEntry> &entries) {
                sentPackets.push_back(entries);
            };
    }
};

TEST_F(NetworkSyncTest, RespectsInterval) {
    syncSystem.setSyncInterval(1.0f);
    context.deltaTime = 0.1f;

    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{10, 10});
    registry.add_component(e, ecs::component::NetworkId{1});

    syncSystem.tick_run(registry);

    EXPECT_TRUE(sentPackets.empty());

    context.deltaTime = 2.0f;
    syncSystem.tick_run(registry);

    EXPECT_FALSE(sentPackets.empty());
}

TEST_F(NetworkSyncTest, CollectsDataCorrectly) {
    syncSystem.setSyncInterval(0.0f);

    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{100.0f, 200.0f});
    registry.add_component(e, ecs::component::Velocity{5.0f, -5.0f});
    registry.add_component(e, ecs::component::NetworkId{42});

    syncSystem.tick_run(registry);

    ASSERT_EQ(sentPackets.size(), 1);
    ASSERT_EQ(sentPackets[0].size(), 1);

    auto &entry = sentPackets[0][0];
    EXPECT_EQ(entry.entityId, 42);
    EXPECT_FLOAT_EQ(entry.x, 100.0f);
    EXPECT_FLOAT_EQ(entry.y, 200.0f);
    EXPECT_FLOAT_EQ(entry.velocityX, 5.0f);
    EXPECT_FLOAT_EQ(entry.velocityY, -5.0f);
}

TEST_F(NetworkSyncTest, PacketSplitting) {
    syncSystem.setSyncInterval(0.0f);

    for (int i = 0; i < 50; ++i) {
        auto e = registry.spawn_entity();
        registry.add_component(e, ecs::component::Position{(float)i, 0});
        registry.add_component(e, ecs::component::NetworkId{(uint32_t)i + 1});
    }

    syncSystem.tick_run(registry);

    EXPECT_EQ(sentPackets.size(), 2);
    if (sentPackets.size() >= 2) {
        EXPECT_EQ(sentPackets[0].size(), 40);
        EXPECT_EQ(sentPackets[1].size(), 10);
    }
}