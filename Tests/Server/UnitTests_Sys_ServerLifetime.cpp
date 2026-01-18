#include "../../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_ServerLifetime.hpp"
#include <gtest/gtest.h>

class ServerLifetimeTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::ServerLifetime lifetimeSystem;
    rtype::system::ServerContext context;

    void SetUp() override {
        registry.register_component<ecs::component::Lifetime>();
        registry.register_component<ecs::component::NetworkId>();

        lifetimeSystem.setContext(&context);
        context.deltaTime = 1.0f;
    }
};

TEST_F(ServerLifetimeTest, EntityExpires) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Lifetime{0.5f, 0.0f});
    registry.add_component(e, ecs::component::NetworkId{10});

    bool callbackCalled = false;
    lifetimeSystem.setExpiredCallback([&](uint32_t id) {
        if (id == 10)
            callbackCalled = true;
    });

    lifetimeSystem.tick_run(registry);

    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(lifetimeSystem.getExpiredEntities().size(), 1);
    EXPECT_EQ(lifetimeSystem.getExpiredEntities()[0], 10);
}

TEST_F(ServerLifetimeTest, EntitySurvives) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Lifetime{10.0f, 0.0f});
    registry.add_component(e, ecs::component::NetworkId{20});

    lifetimeSystem.tick_run(registry);

    EXPECT_TRUE(lifetimeSystem.getExpiredEntities().empty());

    auto &lifetime = registry.get_components<ecs::component::Lifetime>()[e];
    EXPECT_FLOAT_EQ(lifetime->elapsed, 1.0f);
}