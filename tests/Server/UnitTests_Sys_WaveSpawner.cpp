#include <gtest/gtest.h>
#include <functional>
#include "../../R-type/Server/Systems/Sys_WaveSpawner.hpp"
#include "../../R-type/Server/Systems/ServerContext.hpp"
#include "../../R-type/Server/Game/WaveManager.hpp"
#include "../../R-type/Server/Game/LevelLoader.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"

class WaveSpawnerTest : public ::testing::Test {
protected:
    Registry registry;
    rtype::system::WaveSpawner spawnerSystem;
    rtype::system::ServerContext context;
    rtype::WaveManager waveManager;

    void SetUp() override {
        spawnerSystem.setContext(&context);
        spawnerSystem.setWaveManager(&waveManager);
        
        context.gameState = rtype::system::GameState::RUNNING;        
        waveManager.loadLevel(1);
    }
};

TEST_F(WaveSpawnerTest, SpawnLogicIntegration) {
    context.deltaTime = 1.0f; 

    for(int i=0; i<10; ++i) {
        spawnerSystem.tick_run(registry);
        if (!context.entitiesToSpawn.empty()) break;
    }
    ASSERT_FALSE(context.entitiesToSpawn.empty()) << "Aucun spawn détecté après 10 ticks !";
    
    auto& spawn = context.entitiesToSpawn[0];
    EXPECT_NE(spawn.type, network::payload::EntityType::PLAYER);
    EXPECT_GT(spawn.health, 0);
}