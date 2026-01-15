#include <gtest/gtest.h>
#include <unordered_map>
#include "../../Server/Systems/Sys_GameRules.hpp"
#include "../../Server/Systems/ServerContext.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"

// Nous n'avons pas besoin de mocker ServerContext car nous avons le vrai header.
// Nous allons simplement injecter les dépendances nécessaires (la map entityTypes).

class GameRulesTest : public ::testing::Test {
protected:
    Registry registry;
    rtype::system::GameRules rulesSystem;
    rtype::system::ServerContext context;

    // Simulation de la map des entités pour que hasEnemies() fonctionne
    std::unordered_map<uint32_t, network::payload::EntityType> entityTypesMap;

    void SetUp() override {
        // On lie le système au contexte
        rulesSystem.setContext(&context);
        
        // IMPORTANT : On initialise les pointeurs du contexte vers nos maps locales
        // pour éviter le nullptr dans hasEnemies()
        context.entityTypes = &entityTypesMap;
    }
};

TEST_F(GameRulesTest, VictoryCondition) {
    // 1. Setup : Niveau fini et PAS d'ennemis
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = true;
    
    // On s'assure que la map est vide -> hasEnemies() renverra false
    entityTypesMap.clear();

    // 2. Action
    rulesSystem.tick_run(registry);

    // 3. Vérification
    EXPECT_EQ(context.gameState, rtype::system::GameState::VICTORY);
    EXPECT_TRUE(context.victoryTriggered);
}

TEST_F(GameRulesTest, NoVictoryIfEnemiesRemain) {
    // 1. Setup : Niveau fini MAIS il reste un ennemi
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = true;
    
    // On ajoute un ennemi dans la map
    entityTypesMap[100] = network::payload::EntityType::ENEMY_BASIC;

    // 2. Action
    rulesSystem.tick_run(registry);

    // 3. Vérification : Pas encore de victoire
    EXPECT_EQ(context.gameState, rtype::system::GameState::RUNNING);
    EXPECT_FALSE(context.victoryTriggered);
}

TEST_F(GameRulesTest, DefeatCondition) {
    // 1. Setup : Jeu en cours, mais 0 joueurs vivants
    context.gameState = rtype::system::GameState::RUNNING;
    context.alivePlayerCount = 0;
    context.connectedPlayerCount = 2; // Il y avait des joueurs connectés

    // 2. Action
    rulesSystem.tick_run(registry);

    // 3. Vérification
    EXPECT_EQ(context.gameState, rtype::system::GameState::DEFEAT);
    EXPECT_TRUE(context.defeatTriggered);
}

TEST_F(GameRulesTest, NoChangeNormally) {
    // 1. Setup : Jeu normal
    context.gameState = rtype::system::GameState::RUNNING;
    context.levelComplete = false;
    context.alivePlayerCount = 1;
    entityTypesMap.clear(); // Pas d'ennemis, mais levelComplete est false
    
    // 2. Action
    rulesSystem.tick_run(registry);

    // 3. Vérification
    EXPECT_EQ(context.gameState, rtype::system::GameState::RUNNING);
}