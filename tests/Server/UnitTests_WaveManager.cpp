#include <gtest/gtest.h>
#include "../../R-type/Server/Game/WaveManager.hpp"
#include "../../R-type/Server/Game/LevelLoader.hpp"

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
    for(int i=0; i<100; ++i) {
        manager.update(0.1f, cb);
    }
    EXPECT_GE(spawnCount, 1); 
}