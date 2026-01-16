#include <gtest/gtest.h>
#include <functional>
#include "../../Server/Systems/Sys_WaveSpawner.hpp"
#include "../../Server/Systems/ServerContext.hpp"
#include "../../Server/Game/WaveManager.hpp"
#include "../../Server/Game/LevelLoader.hpp"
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
        
        // Charge le niveau 1 par défaut
        waveManager.loadLevel(1);
    }
};

TEST_F(WaveSpawnerTest, SpawnLogicIntegration) {
    // On simule plusieurs frames pour laisser la logique de vague s'initialiser
    // Frame 1 : Peut-être juste la fin du délai
    // Frame 2 : Passage à l'état RUNNING
    // Frame 3 : Premier Spawn effectif
    
    context.deltaTime = 1.0f; 

    // On "pump" le système 10 fois
    for(int i=0; i<10; ++i) {
        spawnerSystem.tick_run(registry);
        if (!context.entitiesToSpawn.empty()) break; // Sort si on a trouvé un spawn
    }

    // Vérification
    ASSERT_FALSE(context.entitiesToSpawn.empty()) << "Aucun spawn détecté après 10 ticks !";
    
    auto& spawn = context.entitiesToSpawn[0];
    EXPECT_NE(spawn.type, network::payload::EntityType::PLAYER);
    EXPECT_GT(spawn.health, 0);
}