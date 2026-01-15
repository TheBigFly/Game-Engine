#include <gtest/gtest.h>
#include <unordered_map>
#include "../../Client/InputManager.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"

class MockGraphicalInput : public graphical_rtype::GraphicalLibrary {
public:
    std::unordered_map<int, bool> keys;
    std::unordered_map<int, bool> buttons;

    bool isBeingPressed(int key) override {
        return keys[key]; 
    }

    bool isMouseButtonPressed(int btn) override {
        return buttons[btn];
    }
    
    std::pair<int, int> getMousePosition() override { return {0,0}; }

    void clear() {}
    void display() {}
    void pollEvents(std::function<void(void)> onClose) {}
};

class InputManagerTest : public ::testing::Test {
protected:
    MockGraphicalInput mockGraph;
    InputManager* inputManager;

    void SetUp() override {
        inputManager = new InputManager(mockGraph);
    }

    void TearDown() override {
        delete inputManager;
    }
};

TEST_F(InputManagerTest, KeyLifecycle_PressedHeldReleased) {
    int keyA = 0; 
    inputManager->trackKey(keyA);

    inputManager->update();
    EXPECT_FALSE(inputManager->isKeyJustPressed(keyA));
    EXPECT_FALSE(inputManager->isKeyHeld(keyA));

    mockGraph.keys[keyA] = true; 
    inputManager->update();
    EXPECT_TRUE(inputManager->isKeyJustPressed(keyA)); 
    EXPECT_TRUE(inputManager->isKeyHeld(keyA)); 

    inputManager->update();
    EXPECT_FALSE(inputManager->isKeyJustPressed(keyA)); 
    EXPECT_TRUE(inputManager->isKeyHeld(keyA)); 

    mockGraph.keys[keyA] = false;
    inputManager->update();
    EXPECT_TRUE(inputManager->isKeyJustReleased(keyA)); 
    EXPECT_FALSE(inputManager->isKeyHeld(keyA));
}

TEST_F(InputManagerTest, MouseLifecycle) {
    int btnLeft = 0;
    inputManager->trackMouseButton(btnLeft);

    mockGraph.buttons[btnLeft] = true;
    inputManager->update();
    EXPECT_TRUE(inputManager->isMouseButtonJustPressed(btnLeft));

    inputManager->update();
    EXPECT_FALSE(inputManager->isMouseButtonJustPressed(btnLeft));
    EXPECT_TRUE(inputManager->isMouseButtonHeld(btnLeft));

    mockGraph.buttons[btnLeft] = false;
    inputManager->update();
    EXPECT_TRUE(inputManager->isMouseButtonJustReleased(btnLeft));
}

TEST_F(InputManagerTest, TrackNewKeysDynamic) {
    int keySpace = 32;
    mockGraph.keys[keySpace] = true;
    inputManager->update();
    EXPECT_TRUE(inputManager->isKeyJustPressed(keySpace));
}