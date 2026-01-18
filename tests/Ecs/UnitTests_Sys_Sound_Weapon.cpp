#include "../../Lib/Ecs/Components/Comp_Sound.hpp"
#include "../../Lib/Ecs/Components/Comp_Weapon.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Sound.hpp"
#include "../../Lib/Ecs/Systems/Sys_Weapon.hpp"
#include "../../Lib/Graphical/DrawableTextures.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include <gtest/gtest.h>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace graphical_rtype {
struct Event {
    int type;
};
} // namespace graphical_rtype

class MockSoundGraphic : public graphical_rtype::GraphicalLibrary {
  public:
    int shootCalls = 0;
    void playShoot() override { shootCalls++; }
    void createWindow(int, int, std::string) override {}
    void display_game_window() override {}
    void clearWindow() override {}
    void drawSprite(std::string, float, float, int, int, int, int, int, int, float, int, int,
                    float) override {}
    void drawSprite(DrawableTextures, float, float) override {}
    void drawText(std::string, float, float, float, int, int, int) override {}
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
    bool isMouseButtonPressed(int) override { return false; }
    bool isBeingPressed(int) override { return false; }
    bool isOpen() const override { return true; }
    void pollEvents() override {}
    void closeWindow() override {}

    void soundUpdate() override {}
    void playKey() override {}

    void drawBackground(const std::string &, float, float, int, int) override {}
    void drawRectangle(float, float, float, float, int, int, int, int) override {}

    std::pair<unsigned int, unsigned int> getWindowSize() const { return {800, 600}; }
};

class SoundWeaponTest : public ::testing::Test {
  protected:
    Registry registry;
    MockSoundGraphic mockGfx;
    ecs::system::Sound soundSystem{mockGfx};
    ecs::system::Weapon weaponSystem;

    void SetUp() override { registry.register_component<ecs::component::Sound>(); }
};

TEST_F(SoundWeaponTest, PlaysShootSound_OnlyOnce) {
    auto e = registry.spawn_entity();

    ecs::component::Sound snd;
    snd.entity = ecs::component::Sound_type::SHOOT;
    snd.played = false;

    registry.add_component(e, std::move(snd));

    soundSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.shootCalls, 1);
    auto &comp = registry.get_components<ecs::component::Sound>()[e];
    EXPECT_TRUE(comp->played);
    soundSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.shootCalls, 1);
}

TEST_F(SoundWeaponTest, IgnoredIfWrongEntityType) {
    auto e = registry.spawn_entity();
    ecs::component::Sound snd;
    snd.entity = static_cast<ecs::component::Sound_type>(999);
    snd.played = false;

    registry.add_component(e, std::move(snd));
    soundSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.shootCalls, 0);
    EXPECT_FALSE(registry.get_components<ecs::component::Sound>()[e]->played);
}

TEST_F(SoundWeaponTest, WeaponSystem_RunsWithoutCrash) {
    weaponSystem.tick_run(registry);
    SUCCEED();
}