#include <gtest/gtest.h>
#include <cstdio>
#include "../../Lib/Graphical/GameSettings.hpp"

class GameSettingsTest : public ::testing::Test {
protected:
    void SetUp() override {
        GameSettings::getInstance().resetToDefaults();
    }

    void TearDown() override {
        GameSettings::getInstance().resetToDefaults();
        std::remove("game_settings.cfg");
    }
};

TEST_F(GameSettingsTest, KeyMapping_SetAndGet) {
    auto& settings = GameSettings::getInstance();

    int defaultKey = settings.getKey(GameAction::MOVE_UP);
    
    settings.setKey(GameAction::MOVE_UP, 65); 
    
    EXPECT_EQ(settings.getKey(GameAction::MOVE_UP), 65);
    EXPECT_NE(settings.getKey(GameAction::MOVE_DOWN), 65);
}

TEST_F(GameSettingsTest, KeyMapping_IsActionKey) {
    auto& settings = GameSettings::getInstance();

    settings.setKey(GameAction::ACTION_PRIMARY, 100);

    EXPECT_TRUE(settings.isActionKey(100, GameAction::ACTION_PRIMARY));
    EXPECT_FALSE(settings.isActionKey(99, GameAction::ACTION_PRIMARY));
}

TEST_F(GameSettingsTest, KeyName_Retrieval) {
    auto& settings = GameSettings::getInstance();
    EXPECT_NO_THROW(settings.getKeyName(1));
}

TEST_F(GameSettingsTest, ColorblindMode_Switching) {
    auto& settings = GameSettings::getInstance();

    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::NONE);

    settings.setColorblindMode(ColorblindMode::PROTANOPIA);
    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::PROTANOPIA);
    EXPECT_EQ(settings.getColorblindModeName(), "Protanopia (Red-blind)");

    settings.setColorblindMode(ColorblindMode::TRITANOPIA);
    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::TRITANOPIA);
    EXPECT_EQ(settings.getColorblindModeName(), "Tritanopia (Blue-blind)");
}

TEST_F(GameSettingsTest, ColorAdjustment_Logic) {
    auto& settings = GameSettings::getInstance();

    settings.setColorblindMode(ColorblindMode::NONE);
    int r = 255, g = 0, b = 0;
    settings.adjustColor(r, g, b);
    EXPECT_EQ(r, 255);
    EXPECT_EQ(g, 0);
    EXPECT_EQ(b, 0);

    settings.setColorblindMode(ColorblindMode::PROTANOPIA);
    r = 255; g = 0; b = 0;
    settings.adjustColor(r, g, b);
    bool hasChanged = (r != 255 || g != 0 || b != 0);
    EXPECT_TRUE(hasChanged);

    settings.setColorblindMode(ColorblindMode::DEUTERANOPIA);
    r = 0; g = 255; b = 0;
    settings.adjustColor(r, g, b);
    hasChanged = (r != 0 || g != 255 || b != 0);
    EXPECT_TRUE(hasChanged);
}

TEST_F(GameSettingsTest, Persistence_SaveAndLoad) {
    auto& settings = GameSettings::getInstance();

    settings.setKey(GameAction::ACTION_SECONDARY, 999);
    settings.setColorblindMode(ColorblindMode::TRITANOPIA);

    settings.save();

    settings.resetToDefaults();
    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::NONE);
    EXPECT_NE(settings.getKey(GameAction::ACTION_SECONDARY), 999);

    settings.load();

    EXPECT_EQ(settings.getKey(GameAction::ACTION_SECONDARY), 999);
    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::TRITANOPIA);
}

TEST_F(GameSettingsTest, ResetToDefaults) {
    auto& settings = GameSettings::getInstance();

    settings.setColorblindMode(ColorblindMode::DEUTERANOPIA);
    settings.resetToDefaults();

    EXPECT_EQ(settings.getColorblindMode(), ColorblindMode::NONE);
    EXPECT_NE(settings.getKey(GameAction::MOVE_UP), 0);
}