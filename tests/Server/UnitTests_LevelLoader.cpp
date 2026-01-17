#include <gtest/gtest.h>
#include "../../R-type/Server/Game/LevelLoader.hpp"
#include "../../R-type/Server/Game/LevelData.hpp"

class LevelLoaderTest : public ::testing::Test {
protected:
    rtype::LevelLoader loader;
};

TEST_F(LevelLoaderTest, LoadDefaultLevel1) {
    auto level = loader.getDefaultLevel(1);
    
    EXPECT_EQ(level.header.levelId, 1);
    EXPECT_NE(level.header.name.find("Stage 1"), std::string::npos);
    EXPECT_GE(level.waves.size(), 3);
    
    const auto& w1 = level.waves[0];
    EXPECT_EQ(w1.id, 1);
    EXPECT_EQ(w1.spawns[0].type, network::payload::EntityType::ENEMY_BASIC);
}

TEST_F(LevelLoaderTest, ParseJsonString) {
    std::string json = R"({
        "header": { "level_id": 42, "name": "Test Level" },
        "waves": [
            {
                "id": 1, 
                "duration": 5.0,
                "spawns": [
                    { "type": "TANK", "delay": 1.0, "y": 100.0 }
                ]
            }
        ]
    })";

    auto level = loader.loadFromJson(json);

    EXPECT_EQ(level.header.levelId, 42);
    EXPECT_EQ(level.header.name, "Test Level");
    ASSERT_EQ(level.waves.size(), 1);
    
    const auto& w = level.waves[0];
    EXPECT_FLOAT_EQ(w.duration, 5.0f);
    ASSERT_EQ(w.spawns.size(), 1);
    EXPECT_EQ(w.spawns[0].type, network::payload::EntityType::ENEMY_TANK);
    EXPECT_FLOAT_EQ(w.spawns[0].y, 100.0f);
}

TEST_F(LevelLoaderTest, ParseInvalidJson) {
    std::string badJson = "{ invalid_json }";
    auto level = loader.loadFromJson(badJson);
    EXPECT_TRUE(level.waves.empty());
}