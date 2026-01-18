#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Systems/Sys_GameRules.hpp"
#include <gtest/gtest.h>
#include <unordered_map>

class GameRulesTest : public ::testing::Test {
  protected:
    Registry registry;
    rtype::system::GameRules rulesSystem;
    rtype::system::ServerContext context;
    std::unordered_map<uint32_t, network::payload::EntityType> entityTypesMap;

    void SetUp() override {
        rulesSystem.setContext(&context);
        context.entityTypes = &entityTypesMap;
    }
};

TEST_F(GameRulesTest, VictoryCondition) {
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = true;
    entityTypesMap.clear();

    rulesSystem.tick_run(registry);

    EXPECT_EQ(context.gameState, rtype::system::GameState::VICTORY);
    EXPECT_TRUE(context.victoryTriggered);
}

TEST_F(GameRulesTest, NoVictoryIfEnemiesRemain) {
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = true;

    entityTypesMap[100] = network::payload::EntityType::ENEMY_BASIC;

    rulesSystem.tick_run(registry);

    EXPECT_EQ(context.gameState, rtype::system::GameState::RUNNING);
    EXPECT_FALSE(context.victoryTriggered);
}

TEST_F(GameRulesTest, DefeatCondition) {
    context.gameState = rtype::system::GameState::RUNNING;
    context.alivePlayerCount = 0;
    context.connectedPlayerCount = 2;

    rulesSystem.tick_run(registry);

    EXPECT_EQ(context.gameState, rtype::system::GameState::DEFEAT);
    EXPECT_TRUE(context.defeatTriggered);
}

TEST_F(GameRulesTest, NoChangeNormally) {
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = false;
    context.alivePlayerCount = 1;
    entityTypesMap.clear();

    rulesSystem.tick_run(registry);

    EXPECT_EQ(context.gameState, rtype::system::GameState::RUNNING);
}