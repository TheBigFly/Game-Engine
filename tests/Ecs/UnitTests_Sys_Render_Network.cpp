#include <gtest/gtest.h>
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Render.hpp"
#include "../../Lib/Ecs/Systems/Sys_Network.hpp"

class RenderNetworkSystemTest : public ::testing::Test {
protected:
    Registry registry;
    void SetUp() override {
    }
};

TEST_F(RenderNetworkSystemTest, RenderSystem_InstantiationAndRun) {
    ecs::system::Render renderSystem;
    EXPECT_NO_THROW(renderSystem.tick_run(registry));
}

TEST_F(RenderNetworkSystemTest, NetworkSystem_InstantiationAndRun) {
    ecs::system::Network networkSystem;
    EXPECT_NO_THROW(networkSystem.tick_run(registry));
}