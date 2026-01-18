#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawBackground.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawSprite.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawText.hpp"
#include "../../Lib/Graphical/DrawableTextures.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include <gtest/gtest.h>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace graphical_rtype {
struct Event {
    int type;
};
} // namespace graphical_rtype

class MockGraphicalRenderer : public graphical_rtype::GraphicalLibrary {
  public:
    int bgDrawCalls = 0;
    int spriteDrawCalls = 0;
    int textDrawCalls = 0;

    std::string lastTextContent;
    std::vector<std::string> spriteDrawOrder;

    void drawBackground(const std::string &texturePath, float pos_x, float pos_y, int width,
                        int height) override {
        bgDrawCalls++;
    }
    void drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height,
                    int rect_height, int rect_width, int left_corner_widht, int left_corner_height,
                    float scale, int nb_sprites, int current_sprite, float text_scale) override {
        spriteDrawCalls++;
        spriteDrawOrder.push_back(sprite);
    }
    void drawSprite(DrawableTextures texture, float pos_x, float pos_y) override {}
    void drawText(std::string text, float pos_x, float pos_y, float scale, int r, int g,
                  int b) override {
        textDrawCalls++;
        lastTextContent = text;
    }

    // --- Dummies ---
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
    bool isMouseButtonPressed(int) override { return false; }

    void createWindow(int, int, std::string) override {}
    void display_game_window() override {}
    void clearWindow() override {}

    bool isBeingPressed(int) override { return false; }
    bool isOpen() const override { return true; }
    void pollEvents() override {}
    void closeWindow() override {}
    void playShoot() override {}
    void soundUpdate() override {}
    void playKey() override {}
    void drawRectangle(float, float, float, float, int, int, int, int) override {}
};

class RenderingSystemTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalRenderer mockGfx;

    void SetUp() override {
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::Button>();
    }
};

TEST_F(RenderingSystemTest, DrawBackground_DrawsOnlyBackgrounds) {
    ecs::system::DrawBackground bgSystem(mockGfx);

    auto e1 = registry.spawn_entity();
    registry.add_component(e1, ecs::component::Position{0, 0});
    registry.add_component(e1, ecs::component::Drawable{"bg.png", 800, 600});
    ecs::component::Scrolling scroll;
    scroll.isBackground = true;
    registry.add_component(e1, std::move(scroll));

    auto e2 = registry.spawn_entity();
    registry.add_component(e2, ecs::component::Position{100, 100});
    registry.add_component(e2, ecs::component::Drawable{"player.png", 32, 32});

    bgSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.bgDrawCalls, 1);
}

TEST_F(RenderingSystemTest, DrawSprite_RespectsLayers) {
    ecs::system::DrawSprite spriteSystem(mockGfx);
    spriteSystem.start_cloak();

    auto e1 = registry.spawn_entity();
    registry.add_component(e1, ecs::component::Position{0, 0});
    ecs::component::Drawable d1{"foreground.png"};
    d1.layer = 2;
    registry.add_component(e1, std::move(d1));

    auto e2 = registry.spawn_entity();
    registry.add_component(e2, ecs::component::Position{0, 0});
    ecs::component::Drawable d2{"background_obj.png"};
    d2.layer = 0;
    registry.add_component(e2, std::move(d2));

    auto e3 = registry.spawn_entity();
    registry.add_component(e3, ecs::component::Position{0, 0});
    ecs::component::Drawable d3{"player.png"};
    d3.layer = 1;
    registry.add_component(e3, std::move(d3));

    spriteSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.spriteDrawCalls, 3);

    if (mockGfx.spriteDrawOrder.size() == 3) {
        EXPECT_EQ(mockGfx.spriteDrawOrder[0], "background_obj.png");
        EXPECT_EQ(mockGfx.spriteDrawOrder[1], "player.png");
        EXPECT_EQ(mockGfx.spriteDrawOrder[2], "foreground.png");
    }
}

TEST_F(RenderingSystemTest, DrawSprite_IgnoredBackgrounds) {
    ecs::system::DrawSprite spriteSystem(mockGfx);

    auto e1 = registry.spawn_entity();
    registry.add_component(e1, ecs::component::Position{0, 0});
    registry.add_component(e1, ecs::component::Drawable{"bg.png"});
    ecs::component::Scrolling scroll;
    scroll.isBackground = true;
    registry.add_component(e1, std::move(scroll));

    auto e2 = registry.spawn_entity();
    registry.add_component(e2, ecs::component::Position{10, 10});
    registry.add_component(e2, ecs::component::Drawable{"ship.png"});

    spriteSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.spriteDrawCalls, 1);
}

TEST_F(RenderingSystemTest, DrawText_StandardAndButtonStates) {
    ecs::system::TextRenderer textSystem(mockGfx);
    auto e1 = registry.spawn_entity();
    registry.add_component(e1, ecs::component::Position{10, 10});
    ecs::component::Text txt1{"Score: 0"};
    txt1.layer = 0;
    registry.add_component(e1, std::move(txt1));
    auto e3 = registry.spawn_entity();
    registry.add_component(e3, ecs::component::Position{10, 100});
    ecs::component::Text txt3{"Quit"};
    txt3.layer = 1;
    registry.add_component(e3, std::move(txt3));
    ecs::component::Button btnHover;
    btnHover.isHovered = true;
    btnHover.isEnabled = true;
    btnHover.hoverPrefix = "> ";
    btnHover.hoverSuffix = " <";
    registry.add_component(e3, std::move(btnHover));
    textSystem.tick_run(registry);
    EXPECT_EQ(mockGfx.textDrawCalls, 2);
    EXPECT_EQ(mockGfx.lastTextContent, "> Quit <");
}