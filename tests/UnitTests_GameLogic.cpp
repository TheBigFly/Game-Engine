#include "../Ecs/Registry/Registry.hpp"
#include "../Ecs/includes/Components.hpp"
#include <gtest/gtest.h>

#include "../Ecs/Systems/Sys_Collision.hpp"
#include "../Ecs/Systems/Sys_Death.hpp"
#include "../Ecs/Systems/Sys_Destruction.hpp"
#include "../Ecs/Systems/Sys_Movement.hpp"

using Position = ecs::component::Position;
using Velocity = ecs::component::Velocity;
using Health = ecs::component::Health;
using Destructible = ecs::component::Destructible; // <--- AJOUTÉ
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

// =============================================================================
//                          TESTS SYSTÈME COLLISION
// =============================================================================

TEST_F(GameLogicTest, CollisionDetectionKillEntity) {
  ecs::system::Collision collisionSystem;

  // --- SETUP ---

  // Joueur : Pos(0,0), Hitbox(10x10), Destructible
  auto player = registry.spawn_entity();
  registry.add_component(player, Position{0.0f, 0.0f});
  // Note: J'assume que ton constructeur Collision prend {width, height} et met offset à 0 par
  // défaut
  registry.add_component(player, CollisionComp{10.0f, 10.0f});
  registry.add_component(player, Destructible{true}); // Il est vivant au début

  // Ennemi : Pos(5,5), Hitbox(10x10), Destructible
  // Il y a chevauchement (Overlap) car 5 < 0+10
  auto enemy = registry.spawn_entity();
  registry.add_component(enemy, Position{5.0f, 5.0f});
  registry.add_component(enemy, CollisionComp{10.0f, 10.0f});
  registry.add_component(enemy, Destructible{true});

  // --- EXECUTION ---
  collisionSystem.tick_run(registry);

  // --- VERIFICATION ---
  auto &destructibles = registry.get_components<Destructible>();

  // Selon ton code (handleCollision), les DEUX entités passent isAlive = false
  ASSERT_TRUE(destructibles[player].has_value());
  ASSERT_TRUE(destructibles[enemy].has_value());

  EXPECT_FALSE(destructibles[player]->isAlive); // Le joueur est mort
  EXPECT_FALSE(destructibles[enemy]->isAlive);  // L'ennemi est mort
}

TEST_F(GameLogicTest, NoCollisionWhenApart) {
  ecs::system::Collision collisionSystem;

  // Joueur à (0,0)
  auto player = registry.spawn_entity();
  registry.add_component(player, Position{0.0f, 0.0f});
  registry.add_component(player, CollisionComp{10.0f, 10.0f});
  registry.add_component(player, Destructible{true});

  // Ennemi loin à (100, 100)
  auto enemy = registry.spawn_entity();
  registry.add_component(enemy, Position{100.0f, 100.0f});
  registry.add_component(enemy, CollisionComp{10.0f, 10.0f});
  registry.add_component(enemy, Destructible{true});

  collisionSystem.tick_run(registry);

  auto &destructibles = registry.get_components<Destructible>();

  // Ils doivent être toujours vivants
  EXPECT_TRUE(destructibles[player]->isAlive);
  EXPECT_TRUE(destructibles[enemy]->isAlive);
}

// =============================================================================
//                          TESTS SYSTÈME DEATH
// =============================================================================

TEST_F(GameLogicTest, DeathSystemUpdatesDestructibleStatus) {
  ecs::system::Death deathSystem;

  // Cas 1 : Entité Vivante (50 HP)
  auto aliveEntity = registry.spawn_entity();
  registry.add_component(aliveEntity, Health{50, 100});    // Current, Max
  registry.add_component(aliveEntity, Destructible{true}); // isAlive = true

  // Cas 2 : Entité qui vient de mourir (0 HP)
  auto deadEntity = registry.spawn_entity();
  registry.add_component(deadEntity, Health{0, 100});
  registry.add_component(deadEntity, Destructible{true}); // Encore marquée vivante avant le système

  // Cas 3 : Entité "Overkill" (-20 HP)
  auto overkillEntity = registry.spawn_entity();
  registry.add_component(overkillEntity, Health{-20, 100});
  registry.add_component(overkillEntity, Destructible{true});

  // --- EXECUTION ---
  deathSystem.tick_run(registry);

  // --- VERIFICATION ---
  auto &destructibles = registry.get_components<Destructible>();

  // 1. Doit rester TRUE
  ASSERT_TRUE(destructibles[aliveEntity].has_value());
  EXPECT_TRUE(destructibles[aliveEntity]->isAlive);

  // 2. Doit passer à FALSE
  ASSERT_TRUE(destructibles[deadEntity].has_value());
  EXPECT_FALSE(destructibles[deadEntity]->isAlive);

  // 3. Doit passer à FALSE
  ASSERT_TRUE(destructibles[overkillEntity].has_value());
  EXPECT_FALSE(destructibles[overkillEntity]->isAlive);
}

// =============================================================================
//                       TESTS SYSTÈME DESTRUCTION
// =============================================================================

TEST_F(GameLogicTest, DestructionSystemRemovesDeadEntities) {
  ecs::system::Destruction destructionSystem;

  // --- SETUP ---

  // 1. Entité condamnée (isAlive = false)
  // Elle a aussi une Position pour vérifier que TOUS les composants partent
  auto deadEntity = registry.spawn_entity();
  registry.add_component(deadEntity, Destructible{false});
  registry.add_component(deadEntity, Position{10, 10});

  // 2. Entité vivante (isAlive = true)
  auto survivor = registry.spawn_entity();
  registry.add_component(survivor, Destructible{true});
  registry.add_component(survivor, Position{20, 20});

  // --- EXECUTION ---
  destructionSystem.tick_run(registry);

  // --- VERIFICATION ---

  // Récupération des tableaux
  auto &destructibles = registry.get_components<Destructible>();
  auto &positions = registry.get_components<Position>();

  // L'entité morte doit avoir été supprimée (kill_entity enlève les composants)
  EXPECT_FALSE(destructibles[deadEntity].has_value())
      << "L'entité morte devrait ne plus avoir de composant Destructible";
  EXPECT_FALSE(positions[deadEntity].has_value())
      << "L'entité morte devrait ne plus avoir de composant Position";

  // Le survivant doit toujours être là
  ASSERT_TRUE(destructibles[survivor].has_value());
  EXPECT_TRUE(destructibles[survivor]->isAlive);
  EXPECT_TRUE(positions[survivor].has_value());
}