#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Client/EntityFactory.hpp"
#include <gtest/gtest.h>

using namespace ecs;

class EntityFactoryTest : public ::testing::Test {
  protected:
    Registry registry;

    void SetUp() override {
        registry.register_component<component::Position>();
        registry.register_component<component::Text>();
        registry.register_component<component::Button>();
        registry.register_component<component::Drawable>();
        registry.register_component<component::SceneEntity>();
        registry.register_component<component::Scrolling>();
    }
};

TEST_F(EntityFactoryTest, CreateTextEntity) {
    size_t entity = EntityFactory::createText(registry, "Hello", 100.f, 200.f, 1.5f,
                                              component::SceneType::Game);

    ASSERT_TRUE(registry.get_components<component::Position>()[entity].has_value());
    ASSERT_TRUE(registry.get_components<component::Text>()[entity].has_value());
    ASSERT_TRUE(registry.get_components<component::SceneEntity>()[entity].has_value());

    auto &pos = registry.get_components<component::Position>()[entity];
    EXPECT_FLOAT_EQ(pos->x, 100.f);
    EXPECT_FLOAT_EQ(pos->y, 200.f);

    auto &scene = registry.get_components<component::SceneEntity>()[entity];
    EXPECT_EQ(scene->scene, component::SceneType::Game);
}

TEST_F(EntityFactoryTest, CreateButtonEntity) {
    size_t entity = EntityFactory::createButton(registry, "ClickMe", 10.f, 10.f, 1, 100.f, 50.f,
                                                component::SceneType::MainMenu);

    ASSERT_TRUE(registry.get_components<component::Button>()[entity].has_value());

    auto &btn = registry.get_components<component::Button>()[entity];
    EXPECT_FLOAT_EQ(btn->width, 100.f);
    EXPECT_FLOAT_EQ(btn->height, 50.f);
    EXPECT_EQ(btn->buttonId, 1);
}

TEST_F(EntityFactoryTest, CreateSpriteSimple) {
    size_t entity = EntityFactory::createSprite(registry, "assets/ship.png", 50.f, 50.f, 32, 32, 1,
                                                component::SceneType::Game);

    ASSERT_TRUE(registry.get_components<component::Drawable>()[entity].has_value());
    ASSERT_TRUE(registry.get_components<component::Position>()[entity].has_value());
}

TEST_F(EntityFactoryTest, CreateSpriteComplex) {
    size_t entity = EntityFactory::createSprite(registry, "assets/sheet.png", 0.f, 0.f, 64, 64, 32,
                                                32, 0, 0, 2, 2.0f, component::SceneType::Game);

    ASSERT_TRUE(registry.get_components<component::Drawable>()[entity].has_value());
    auto &pos = registry.get_components<component::Position>()[entity];
    EXPECT_FLOAT_EQ(pos->x, 0.f);
}

TEST_F(EntityFactoryTest, CreateBackground) {
    size_t entity =
        EntityFactory::createBackground(registry, "assets/bg.png", 0.f, 0.f, 1920, 1080, -2.0f,
                                        -1920.f, 1920.f, component::SceneType::Game);

    ASSERT_TRUE(registry.get_components<component::Scrolling>()[entity].has_value());
    auto &scroll = registry.get_components<component::Scrolling>()[entity];
    EXPECT_FLOAT_EQ(scroll->speedX, -2.0f);

    ASSERT_TRUE(registry.get_components<component::Drawable>()[entity].has_value());
}