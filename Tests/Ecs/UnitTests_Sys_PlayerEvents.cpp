#include <gtest/gtest.h>
#include <map>
#include <memory>
#include <string>
#include <vector>
#define private public
#define protected public
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_PlayerEvents.hpp"
#include "../../Lib/Graphical/DrawableTextures.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#undef private
#undef protected

namespace graphical_rtype {
struct Event {
    int type;
};
} // namespace graphical_rtype

class MockInputRenderer : public graphical_rtype::GraphicalLibrary {
  public:
    std::map<int, bool> keyStates;
    void setKeyPressed(int key, bool pressed) { keyStates[key] = pressed; }
    bool isBeingPressed(int key) override {
        if (keyStates.find(key) == keyStates.end()) {
            return false;
        }
        return keyStates[key];
    }
    void createWindow(int, int, std::string) override {}
    void display_game_window() override {}
    void clearWindow() override {}
    void drawSprite(std::string, float, float, int, int, int, int, int, int, float, int, int,
                    float) override {}
    // void drawSprite(DrawableTextures, float, float) override {}
    void drawText(std::string, float, float, float, int, int, int) override {}
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
    bool isMouseButtonPressed(int) override { return false; }
    bool isOpen() const override { return true; }
    void pollEvents() override {}
    void closeWindow() override {}
    void playShoot() override {}
    void soundUpdate() override {}
    void playKey() override {}
    void drawBackground(const std::string &, float, float, int, int) override {}
    void drawRectangle(float, float, float, float, int, int, int, int) override {}
    std::pair<unsigned int, unsigned int> getWindowSize() const { return {800, 600}; }
};

class PlayerEventsTest : public ::testing::Test {
  protected:
    Registry registry;
    MockInputRenderer mockGfx;
    std::unique_ptr<ecs::system::Sys_PlayerEvents> eventSystem;

    void SetUp() override {
        eventSystem = std::make_unique<ecs::system::Sys_PlayerEvents>(mockGfx);
    }
};

TEST_F(PlayerEventsTest, InitialState_AllKeysUp) {
    for (int i = 0; i < ecs::system::ACTION_COUNT; ++i) {
        EXPECT_EQ(eventSystem->player.actions[i], ecs::system::KEY_UP);
    }
}

TEST_F(PlayerEventsTest, KeyLifecycle_Z_MoveUp) {
    int keyZ = 'Z';
    auto actionIndex = ecs::system::MOVE_UP;

    mockGfx.setKeyPressed(keyZ, true);
    eventSystem->tick_run(registry);

    EXPECT_EQ(eventSystem->player.actions[actionIndex], ecs::system::KEY_PRESSED)
        << "L'état devrait être PRESSED lors du premier tick d'appui";
    eventSystem->tick_run(registry);

    EXPECT_EQ(eventSystem->player.actions[actionIndex], ecs::system::KEY_DOWN)
        << "L'état devrait passer à DOWN si la touche reste appuyée";

    mockGfx.setKeyPressed(keyZ, false);
    eventSystem->tick_run(registry);

    EXPECT_EQ(eventSystem->player.actions[actionIndex], ecs::system::KEY_RELEASED)
        << "L'état devrait passer à RELEASED juste après le relâchement";
    eventSystem->tick_run(registry);

    EXPECT_EQ(eventSystem->player.actions[actionIndex], ecs::system::KEY_UP)
        << "L'état devrait revenir à UP après le tick RELEASED";
}

TEST_F(PlayerEventsTest, Mapping_CheckDefaultBindings) {
    mockGfx.setKeyPressed(' ', true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::SHOOT], ecs::system::KEY_PRESSED);
    mockGfx.setKeyPressed(' ', false);
    mockGfx.setKeyPressed('Z', true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_UP], ecs::system::KEY_PRESSED);
    mockGfx.setKeyPressed('Z', false);
    mockGfx.setKeyPressed('S', true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_DOWN], ecs::system::KEY_PRESSED);
    mockGfx.setKeyPressed('S', false);
    mockGfx.setKeyPressed('Q', true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_LEFT], ecs::system::KEY_PRESSED);
    mockGfx.setKeyPressed('Q', false);
    mockGfx.setKeyPressed('D', true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_RIGHT], ecs::system::KEY_PRESSED);
    mockGfx.setKeyPressed('D', false);
    mockGfx.setKeyPressed(27, true);
    eventSystem->tick_run(registry);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::EXIT], ecs::system::KEY_PRESSED);
}

TEST_F(PlayerEventsTest, MultiKey_MoveDiagonalAndShoot) {
    mockGfx.setKeyPressed('Z', true);
    mockGfx.setKeyPressed('D', true);
    mockGfx.setKeyPressed(' ', true);

    eventSystem->tick_run(registry);

    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_UP], ecs::system::KEY_PRESSED);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_RIGHT], ecs::system::KEY_PRESSED);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::SHOOT], ecs::system::KEY_PRESSED);
    EXPECT_EQ(eventSystem->player.actions[ecs::system::MOVE_LEFT], ecs::system::KEY_UP);
}