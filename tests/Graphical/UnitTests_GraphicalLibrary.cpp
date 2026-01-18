#include <gtest/gtest.h>
#include <SFML/Graphics.hpp>
#include <memory>
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Graphical/DrawableTextures.hpp"

class GraphicalLibraryTest : public ::testing::Test {
protected:
    std::unique_ptr<graphical_rtype::GraphicalLibrary> lib;

    void SetUp() override {
        lib = std::make_unique<graphical_rtype::GraphicalLibrary>();
    }

    void TearDown() override {
        if (lib && lib->isOpen()) {
            lib->closeWindow();
        }
    }
};

TEST_F(GraphicalLibraryTest, WindowLifecycle) {
    EXPECT_FALSE(lib->isOpen());
    lib->createWindow(800, 600, "Test Unit Window");
    EXPECT_TRUE(lib->isOpen());
    auto size = lib->getWindowSize();
    EXPECT_EQ(size.first, 800);
    EXPECT_EQ(size.second, 600);
    lib->closeWindow();
    EXPECT_FALSE(lib->isOpen());
}

TEST_F(GraphicalLibraryTest, MissingResourcesDoNotCrash) {
    lib->createWindow(100, 100, "Safety Test");
    EXPECT_NO_THROW(lib->drawSprite("fichier_inexistant.png", 0, 0, 10, 10, 10, 10, 0, 0, 1.0f, 1, 1, 1.0f));
    EXPECT_NO_THROW(lib->drawBackground("bg_missing.png", 0, 0, 800, 600));
    EXPECT_NO_THROW(lib->playShoot());
    EXPECT_NO_THROW(lib->playKey());
    EXPECT_NO_THROW(lib->soundUpdate());
}

TEST_F(GraphicalLibraryTest, InputMethodsAreSafe) {
    EXPECT_FALSE(lib->isMouseButtonPressed(0));
    EXPECT_FALSE(lib->isBeingPressed(graphical_rtype::Key::Space));
    lib->createWindow(100, 100, "Input Test");
    auto pos = lib->getMousePosition();
    EXPECT_GE(pos.first, -10000); 
}

TEST_F(GraphicalLibraryTest, DrawPrimitives) {
    lib->createWindow(200, 200, "Draw Test");
    EXPECT_NO_THROW(lib->clearWindow());
    EXPECT_NO_THROW(lib->drawRectangle(10, 10, 50, 50, 255, 0, 0));
    EXPECT_NO_THROW(lib->drawText("Hello World", 0, 0, 1.0f));
    EXPECT_NO_THROW(lib->display_game_window());
}

TEST_F(GraphicalLibraryTest, PollEventsDoesNotBlock) {
    lib->createWindow(100, 100, "Poll Test");
    EXPECT_NO_THROW(lib->pollEvents());
}