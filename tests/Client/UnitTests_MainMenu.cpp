#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/MainMenuScene.hpp"
#include "../../R-type/Client/SceneManager.hpp"
#include <gtest/gtest.h>

using namespace ecs;

class MockGraphical : public graphical_rtype::GraphicalLibrary {
  public:
    std::pair<unsigned int, unsigned int> getWindowSize() { return {800, 600}; }
    void closeWindow() {}
    void clear() {}
    void display() {}
    void pollEvents(std::function<void(void)>) {}

    bool isBeingPressed(int) override { return false; }
    bool isMouseButtonPressed(int) override { return false; }
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
};

class MockNetworkFactory : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClient : public LobbyClient {
  public:
    explicit MockLobbyClient(network::INetworkFactory &f) : LobbyClient(f) {}
    bool _connected = true;
    bool isConnected() const override { return _connected; }

    void createLobby(const std::string &) {}
};

class MainMenuTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphical graphical;
    MockNetworkFactory netFactory;
    MockLobbyClient lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::MainMenuScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::MainMenuScene(graphical, lobbyClient, inputManager, netFactory,
                                              "127.0.0.1");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(MainMenuTest, Initialization_Connected) {
    lobbyClient._connected = true;
    scene->onEnter(registry);

    auto &buttons = registry.get_components<ecs::component::Button>();
    int buttonCount = 0;
    for (size_t i = 0; i < buttons.size(); i++) {
        if (buttons[i].has_value())
            buttonCount++;
    }
    EXPECT_GE(buttonCount, 3);
}

TEST_F(MainMenuTest, ClickCreateLobby) {
    lobbyClient._connected = true;
    scene->onEnter(registry);

    auto &buttons = registry.get_components<ecs::component::Button>();
    bool found = false;

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (buttons[i].has_value() && buttons[i]->buttonId == 1) {
            buttons[i]->wasClicked = true;
            found = true;
            break;
        }
    }
    ASSERT_TRUE(found);

    scene->tick_run(registry);
}