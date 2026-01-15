#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/includes/Components.hpp"
#include <gtest/gtest.h>

#include "../../Lib/Ecs/Systems/Sys_Collision.hpp"
#include "../../Lib/Ecs/Systems/Sys_Death.hpp"
#include "../../Lib/Ecs/Systems/Sys_Destruction.hpp"
#include "../../Lib/Ecs/Systems/Sys_Movement.hpp"

using Position = ecs::component::Position;
using Velocity = ecs::component::Velocity;
using Health = ecs::component::Health;
using Destructible = ecs::component::Destructible;
using CollisionComp = ecs::component::Collision;

class GameLogicTest : public ::testing::Test {
  protected:
    Registry registry;

    void SetUp() override {
        registry.register_component<Position>();
        registry.register_component<Velocity>();
        registry.register_component<CollisionComp>();
        registry.register_component<Health>();
        registry.register_component<Destructible>();
    }
};

TEST_F(GameLogicTest, MovementApplyVelocityCorrectly) {
    ecs::system::Movement movementSystem;
    movementSystem.setDeltaTime(1.0f);

    auto entity = registry.spawn_entity();
    registry.add_component(entity, Position{0.0f, 0.0f});
    registry.add_component(entity, Velocity{10.0f, -5.0f});

    movementSystem.tick_run(registry);

    auto &pos = registry.get_components<Position>()[entity];
    ASSERT_TRUE(pos.has_value());
    EXPECT_FLOAT_EQ(pos->x, 10.0f);
    EXPECT_FLOAT_EQ(pos->y, -5.0f);
}

TEST_F(GameLogicTest, CollisionDetectionKillEntity) {
    ecs::system::Collision collisionSystem;

    auto player = registry.spawn_entity();
    registry.add_component(player, Position{0.0f, 0.0f});

    registry.add_component(player, CollisionComp{10.0f, 10.0f});
    registry.add_component(player, Destructible{true});

    auto enemy = registry.spawn_entity();
    registry.add_component(enemy, Position{5.0f, 5.0f});
    registry.add_component(enemy, CollisionComp{10.0f, 10.0f});
    registry.add_component(enemy, Destructible{true});

    collisionSystem.tick_run(registry);

    auto &destructibles = registry.get_components<Destructible>();

    ASSERT_TRUE(destructibles[player].has_value());
    ASSERT_TRUE(destructibles[enemy].has_value());

    EXPECT_FALSE(destructibles[player]->isAlive);
    EXPECT_FALSE(destructibles[enemy]->isAlive);
}

TEST_F(GameLogicTest, NoCollisionWhenApart) {
    ecs::system::Collision collisionSystem;

    auto player = registry.spawn_entity();
    registry.add_component(player, Position{0.0f, 0.0f});
    registry.add_component(player, CollisionComp{10.0f, 10.0f});
    registry.add_component(player, Destructible{true});

    auto enemy = registry.spawn_entity();
    registry.add_component(enemy, Position{100.0f, 100.0f});
    registry.add_component(enemy, CollisionComp{10.0f, 10.0f});
    registry.add_component(enemy, Destructible{true});

    collisionSystem.tick_run(registry);

    auto &destructibles = registry.get_components<Destructible>();

    EXPECT_TRUE(destructibles[player]->isAlive);
    EXPECT_TRUE(destructibles[enemy]->isAlive);
}

TEST_F(GameLogicTest, DeathSystemUpdatesDestructibleStatus) {
    ecs::system::Death deathSystem;

    auto aliveEntity = registry.spawn_entity();
    registry.add_component(aliveEntity, Health{50, 100});
    registry.add_component(aliveEntity, Destructible{true});

    auto deadEntity = registry.spawn_entity();
    registry.add_component(deadEntity, Health{0, 100});
    registry.add_component(deadEntity, Destructible{true});
    auto overkillEntity = registry.spawn_entity();
    registry.add_component(overkillEntity, Health{-20, 100});
    registry.add_component(overkillEntity, Destructible{true});

    deathSystem.tick_run(registry);

    auto &destructibles = registry.get_components<Destructible>();

    ASSERT_TRUE(destructibles[aliveEntity].has_value());
    EXPECT_TRUE(destructibles[aliveEntity]->isAlive);

    ASSERT_TRUE(destructibles[deadEntity].has_value());
    EXPECT_FALSE(destructibles[deadEntity]->isAlive);

    ASSERT_TRUE(destructibles[overkillEntity].has_value());
    EXPECT_FALSE(destructibles[overkillEntity]->isAlive);
}

TEST_F(GameLogicTest, DestructionSystemRemovesDeadEntities) {
    ecs::system::Destruction destructionSystem;

    auto deadEntity = registry.spawn_entity();
    registry.add_component(deadEntity, Destructible{false});
    registry.add_component(deadEntity, Position{10, 10});

    auto survivor = registry.spawn_entity();
    registry.add_component(survivor, Destructible{true});
    registry.add_component(survivor, Position{20, 20});

    destructionSystem.tick_run(registry);
    auto &destructibles = registry.get_components<Destructible>();
    auto &positions = registry.get_components<Position>();

    EXPECT_FALSE(destructibles[deadEntity].has_value())
        << "L'entité morte devrait ne plus avoir de composant Destructible";
    EXPECT_FALSE(positions[deadEntity].has_value())
        << "L'entité morte devrait ne plus avoir de composant Position";

    ASSERT_TRUE(destructibles[survivor].has_value());
    EXPECT_TRUE(destructibles[survivor]->isAlive);
    EXPECT_TRUE(positions[survivor].has_value());
}

TEST_F(GameLogicTest, DeathSystemHandlesMissingComponents) {
    ecs::system::Death deathSystem;

    auto entityNoDestructible = registry.spawn_entity();
    registry.add_component(entityNoDestructible, Health{0});

    auto entityNoHealth = registry.spawn_entity();
    registry.add_component(entityNoHealth, Destructible{true});

    EXPECT_NO_THROW(deathSystem.tick_run(registry));

    auto &destructibles = registry.get_components<Destructible>();

    ASSERT_TRUE(destructibles[entityNoHealth].has_value());
    EXPECT_TRUE(destructibles[entityNoHealth]->isAlive);
}