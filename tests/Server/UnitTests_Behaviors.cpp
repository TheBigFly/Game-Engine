#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "../../R-type/Server/Game/Behaviors/ZigzagBehavior.hpp"
#include "../../R-type/Server/Game/Behaviors/ShooterBehavior.hpp"
#include "../../R-type/Server/Game/Behaviors/BossBehavior.hpp"
#include "../../R-type/Server/Game/Behaviors/LinearBehavior.hpp"
#include "../../R-type/Server/Game/Behaviors/PodBehavior.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Components/Comp_PodState.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"

namespace rtype {
    size_t createEntity(Registry& reg, float x, float y) {
        auto e = reg.spawn_entity();
        reg.add_component(e, ecs::component::Position{x, y});
        reg.add_component(e, ecs::component::Velocity{0, 0});
        return e;
    }
}

class BehaviorTest : public ::testing::Test {
protected:
    Registry registry;
    rtype::behavior::BehaviorContext ctx;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Velocity>();
        // AJOUT : Composants nécessaires pour le Pod
        registry.register_component<ecs::component::PodState>();
        registry.register_component<ecs::component::NetworkId>();
        
        ctx.deltaTime = 0.1f;
        ctx.shootCallback = [](uint32_t, float, float){};
    }
};

TEST_F(BehaviorTest, LinearMovement) {
    auto e = rtype::createEntity(registry, 100, 100);
    rtype::behavior::LinearBehavior linear(-50.0f); 

    linear.update(registry, e, 1, ctx);

    auto& vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, -50.0f);
    EXPECT_FLOAT_EQ(vel->y, 0.0f);
}

TEST_F(BehaviorTest, ZigzagMovement) {
    auto e = rtype::createEntity(registry, 100, 100);
    rtype::behavior::ZigzagBehavior zigzag(-50.0f, 50.0f, 2.0f);
    zigzag.update(registry, e, 1, ctx);
    auto& vel = registry.get_components<ecs::component::Velocity>()[e];    
    EXPECT_FLOAT_EQ(vel->x, -50.0f);
    EXPECT_NEAR(vel->y, std::sin(0.2f) * 50.0f, 0.01f);
}

TEST_F(BehaviorTest, ShooterMovesThenStops) {
    auto e = rtype::createEntity(registry, 700.0f, 300.0f);
    
    rtype::behavior::ShooterBehavior shooter(-100.0f, 0.8f, 1.0f);

    shooter.update(registry, e, 1, ctx);
    auto& vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, -100.0f);

    registry.get_components<ecs::component::Position>()[e]->x = 600.0f;
    shooter.update(registry, e, 1, ctx);
    
    EXPECT_FLOAT_EQ(vel->x, 0.0f); 
}

TEST_F(BehaviorTest, ShooterShootsWhenStopped) {
    auto e = rtype::createEntity(registry, 100.0f, 300.0f);
    rtype::behavior::ShooterBehavior shooter(-100.0f, 0.8f, 0.15f);

    int shootCount = 0;
    ctx.shootCallback = [&](uint32_t id, float x, float y) {
        shootCount++;
        EXPECT_EQ(id, 1);
    };

    shooter.update(registry, e, 1, ctx);
    EXPECT_EQ(shootCount, 1);

    shooter.update(registry, e, 1, ctx);
    EXPECT_EQ(shootCount, 1);
    
    shooter.update(registry, e, 1, ctx);
    EXPECT_EQ(shootCount, 2);
}

TEST_F(BehaviorTest, BossLogic) {
    auto e = rtype::createEntity(registry, 700.0f, 300.0f);
    
    rtype::behavior::BossBehavior boss(-50.0f, 0.8f, 10.0f, 1.0f);

    boss.update(registry, e, 1, ctx);
    auto& vel = registry.get_components<ecs::component::Velocity>()[e];
    EXPECT_FLOAT_EQ(vel->x, -50.0f);

    registry.get_components<ecs::component::Position>()[e]->x = 600.0f;
    boss.update(registry, e, 1, ctx);
    
    EXPECT_FLOAT_EQ(vel->x, 0.0f);
    EXPECT_NE(vel->y, 0.0f);
}

TEST_F(BehaviorTest, BossClamping) {
    auto e = rtype::createEntity(registry, 600.0f, -500.0f);
    rtype::behavior::BossBehavior boss(-50.0f, 0.8f, 10.0f, 1.0f);

    boss.update(registry, e, 1, ctx);
    
    auto& pos = registry.get_components<ecs::component::Position>()[e];
    auto& vel = registry.get_components<ecs::component::Velocity>()[e];

    EXPECT_GE(pos->y, 100.0f); 
    EXPECT_GT(vel->y, 0.0f);
}

TEST_F(BehaviorTest, PodFollowsOwner) {
    auto player = registry.spawn_entity();
    registry.add_component(player, ecs::component::Position{200.0f, 300.0f});
    registry.add_component(player, ecs::component::NetworkId{10});

    auto pod = rtype::createEntity(registry, 0.0f, 0.0f); 
    registry.add_component(pod, ecs::component::PodState{10, true, true}); 

    rtype::behavior::PodBehavior podBehavior(200.0f, 50.0f, 0.0f); 
    podBehavior.update(registry, pod, 2, ctx); 

    auto& vel = registry.get_components<ecs::component::Velocity>()[pod];
    
    EXPECT_GT(vel->x, 0.0f);
    EXPECT_GT(vel->y, 0.0f);
}

TEST_F(BehaviorTest, PodMovesIndependently) {
    auto pod = rtype::createEntity(registry, 100.0f, 100.0f);
    registry.add_component(pod, ecs::component::PodState{10, true, false}); 

    rtype::behavior::PodBehavior podBehavior(200.0f, 50.0f, 0.0f);

    podBehavior.update(registry, pod, 2, ctx);
    SUCCEED();
}