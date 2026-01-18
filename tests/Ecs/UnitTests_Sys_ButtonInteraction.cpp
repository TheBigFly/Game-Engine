#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_ButtonInteraction.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include <gtest/gtest.h>
#include <string>
#include <utility>

using namespace ecs::system;

namespace graphical_rtype {
struct Event {
    int type;
};
} // namespace graphical_rtype

class MockGraphical : public graphical_rtype::GraphicalLibrary {
  public:
    int mockMouseX = 0;
    int mockMouseY = 0;
    bool mockMousePressed = false;

    std::pair<int, int> getMousePosition() override { return {mockMouseX, mockMouseY}; }
    bool isMouseButtonPressed(int button) override { return mockMousePressed; }

    std::pair<unsigned int, unsigned int> getWindowSize() const { return {800, 600}; }

    void playKey() override {}
    bool isOpen() const { return true; }
    void close() {}
    void clear() {}
    void clear(int, int, int) {}
    void display() {}
    bool pollEvent(graphical_rtype::Event &e) { return false; }
    void draw(const std::string &, float, float, float, float, float, float, float, float, int) {}
    void drawText(const std::string &, float, float, float, float, float, float, float) {}
    bool isBeingPressed(int) { return false; }
    void playShoot() {}
    void playExplosion() {}
    void playPowerUp() {}
    void playMusic() {}
    void stopMusic() {}
    void setMusicVolume(float) {}
    void setSoundVolume(float) {}
};

class ButtonInteractionTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphical mockGfx;
    ButtonInteraction buttonSystem{mockGfx};

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Button>();
    }
};
/*
TEST_F(ButtonInteractionTest, HoverDetection) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0.0f, 0.0f});
    registry.add_component(e, std::move(ecs::component::Button{100.0f, 100.0f, 1}));
    mockGfx.mockMouseX = 10;
    mockGfx.mockMouseY = 10;

    buttonSystem.tick_run(registry);

    auto& btn = registry.get_components<ecs::component::Button>()[e];
    EXPECT_TRUE(btn->isHovered) << "La souris (10,10) devrait être sur le bouton (0,0 - 100x100)";
}

TEST_F(ButtonInteractionTest, ClickDetection) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0.0f, 0.0f});
    registry.add_component(e, std::move(ecs::component::Button{100.0f, 100.0f, 2}));

    mockGfx.mockMouseX = 10;
    mockGfx.mockMouseY = 10;
    mockGfx.mockMousePressed = false;
    buttonSystem.tick_run(registry);

    auto& btn = registry.get_components<ecs::component::Button>()[e];
    EXPECT_TRUE(btn->isHovered);
    EXPECT_FALSE(btn->wasClicked);

    mockGfx.mockMousePressed = true;
    buttonSystem.tick_run(registry);

    EXPECT_TRUE(btn->wasClicked);
}

TEST_F(ButtonInteractionTest, DisabledButtonIgnoresInteraction) {
    auto e = registry.spawn_entity();
    registry.add_component(e, ecs::component::Position{0.0f, 0.0f});

    ecs::component::Button btn{100.0f, 100.0f, 3};
    btn.isEnabled = false;
    registry.add_component(e, std::move(btn));

    mockGfx.mockMouseX = 10;
    mockGfx.mockMouseY = 10;
    mockGfx.mockMousePressed = true;

    buttonSystem.tick_run(registry);

    auto& resBtn = registry.get_components<ecs::component::Button>()[e];
    EXPECT_FALSE(resBtn->isHovered);
    EXPECT_FALSE(resBtn->wasClicked);
}*/