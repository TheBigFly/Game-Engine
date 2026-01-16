#include <gtest/gtest.h>
#include "../../Server/Game/WaveManager.hpp"
#include "../../Server/Game/LevelLoader.hpp"

class WaveManagerTest : public ::testing::Test {
protected:
    rtype::WaveManager manager;
};

TEST_F(WaveManagerTest, LoadLevel) {
    manager.loadLevel(1);
    EXPECT_EQ(manager.getCurrentWaveIndex(), 0);
    EXPECT_FALSE(manager.isLevelComplete());
}

TEST_F(WaveManagerTest, SpawnLogic_Level1) {
    manager.loadLevel(1);

    int spawnCount = 0;
    auto cb = [&](network::payload::EntityType t, float x, float y) {
        spawnCount++;
    };

    // On boucle généreusement (10 secondes par pas de 0.1s)
    // Cela laisse le temps à la vague de démarrer et aux premiers ennemis d'arriver.
    for(int i=0; i<100; ++i) {
        manager.update(0.1f, cb);
    }
    
    // Le niveau 1 contient 5 ennemis dans la première vague.
    // On doit en avoir vu au moins un.
    EXPECT_GE(spawnCount, 1); 
}