#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <vector>
#include <set>
#include <utility>
#include "../../R-type/Client/WaitingRoomScene.hpp"
#include "../../R-type/Client/SceneManager.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"

namespace graphical_rtype {
    struct Event {
        int type;
        struct Size { unsigned int width; unsigned int height; } size;
        struct Key { int code; } key;
    };
}

class MockGraphical : public graphical_rtype::GraphicalLibrary {
public:
    std::set<int> pressedKeys;
    void press(int key) { pressedKeys.insert(key); }
    void release(int key) { pressedKeys.erase(key); }
    bool isBeingPressed(int key) override { return pressedKeys.count(key) > 0; }
    
    bool isOpen() const { return true; }
    void close() {}
    void clear() {}
    void clear(int, int, int) {}
    void display() {}
    bool pollEvent(graphical_rtype::Event&) { return false; }
    std::pair<unsigned int, unsigned int> getWindowSize() const { return {800, 600}; }
    void draw(const std::string&, float, float, float, float, float, float, float, float, int) {}
    void drawText(const std::string&, float, float, float, float, float, float, float) {}
    std::pair<int, int> getMousePosition() { return {0,0}; }
    bool isMouseButtonPressed(int) { return false; }
    void playKey() {}
    void playShoot() {}
    void playExplosion() {}
    void playPowerUp() {}
    void playMusic() {}
    void stopMusic() {}
    void setMusicVolume(float) {}
    void setSoundVolume(float) {}
};

class MockNetworkFactory : public network::INetworkFactory {
public:
    std::unique_ptr<network::ITcpClient> createTcpClient() override { return nullptr; }
    std::unique_ptr<network::ITcpServer> createTcpServer() override { return nullptr; } 
    std::unique_ptr<network::IClient> createClient() override { return nullptr; }
    std::unique_ptr<network::IServer> createServer() override { return nullptr; }
};

class WaitingRoomSceneTest : public ::testing::Test {
protected:
    MockGraphical gfx;
    MockNetworkFactory netFactory;
    Registry registry; 

    InputManager inputManager{gfx};
    LobbyClient lobbyClient{netFactory}; 
    SceneManager sceneManager; 

    WaitingRoomSceneTest() : sceneManager(registry) {}

    void SetUp() override {
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();        
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Velocity>();
    }
    
    void simulateKeyPress(int key) { gfx.press(key); }
    void simulateKeyRelease(int key) { gfx.release(key); }
    void tickWithKey(ecs::scene::WaitingRoomScene& scene, int key) {
        simulateKeyPress(key);
        scene.tick_run(registry);
        simulateKeyRelease(key);
    }
};

/*
TEST_F(WaitingRoomSceneTest, Initialization_CreatesEntities) {
    ecs::scene::WaitingRoomScene scene(gfx, lobbyClient, inputManager, netFactory, "127.0.0.1", "Player1");
    scene.onEnter(registry);
    auto& texts = registry.get_components<ecs::component::Text>();
    EXPECT_GT(texts.size(), 5);
}

TEST_F(WaitingRoomSceneTest, Chat_TypingLogic) {
    ecs::scene::WaitingRoomScene scene(gfx, lobbyClient, inputManager, netFactory, "127.0.0.1", "Player1");
    scene.onEnter(registry);
    tickWithKey(scene, 'C');
    tickWithKey(scene, 'H');
    tickWithKey(scene, 'I');
    auto& texts = registry.get_components<ecs::component::Text>();
    bool textUpdated = false;
    for (const auto& txt : texts) {
        if (txt && txt->content.find("> HI") != std::string::npos) {
            textUpdated = true;
            break;
        }
    }
    EXPECT_TRUE(textUpdated);
}

TEST_F(WaitingRoomSceneTest, Chat_SendMessage) {
    ecs::scene::WaitingRoomScene scene(gfx, lobbyClient, inputManager, netFactory, "127.0.0.1", "Player1");
    scene.onEnter(registry);
    tickWithKey(scene, 'C');
    tickWithKey(scene, 'A');
    tickWithKey(scene, graphical_rtype::Key::Enter);
    tickWithKey(scene, 'B');
    auto& texts = registry.get_components<ecs::component::Text>();
    bool bufferCleared = true;
    for (const auto& txt : texts) {
        if (txt && txt->content.find("> AB") != std::string::npos) {
            bufferCleared = false;
            break;
        }
    }
    EXPECT_TRUE(bufferCleared);
}

TEST_F(WaitingRoomSceneTest, Navigation_LeaveLobby) {
    ecs::scene::WaitingRoomScene scene(gfx, lobbyClient, inputManager, netFactory, "127.0.0.1", "Player1");
    scene.setSceneManager(&sceneManager);
    scene.onEnter(registry);
    tickWithKey(scene, graphical_rtype::Key::Escape);
    SUCCEED();
}

TEST_F(WaitingRoomSceneTest, UpdatePlayerList_DoesNotCrash) {
    ecs::scene::WaitingRoomScene scene(gfx, lobbyClient, inputManager, netFactory, "127.0.0.1", "Player1");
    scene.onEnter(registry);
    scene.tick_run(registry);
    SUCCEED();
}*/