#include <gtest/gtest.h>
#include <map>

namespace boost {
namespace asio {
class io_context {};
} // namespace asio
} // namespace boost

#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_DeltaTime.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Client/GameScene.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalGS : public graphical_rtype::GraphicalLibrary {
  public:
    std::map<int, bool> keys;
    std::pair<unsigned int, unsigned int> getWindowSize() { return {800, 600}; }
    void closeWindow() override {}
    void clear() {}
    void display() {}
    void pollEvents(std::function<void(void)>) {}

    bool isBeingPressed(int key) override { return keys[key]; }
    bool isMouseButtonPressed(int) override { return false; }
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
};

class MockNetworkFactoryGS : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientGS : public LobbyClient {
  public:
    explicit MockLobbyClientGS(network::INetworkFactory &f) : LobbyClient(f) {}
    void leaveLobby(uint8_t) {}
};

class GameSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalGS graphical;
    MockNetworkFactoryGS netFactory;
    MockLobbyClientGS lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::GameScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();
        registry.register_component<ecs::component::DeltaTime>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::GameScene(graphical, lobbyClient, inputManager, netFactory,
                                          "127.0.0.1", 4242, "Player1");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(GameSceneTest, InitializationAndConnect) {
    scene->onEnter(registry);
    SUCCEED();
}

TEST_F(GameSceneTest, InputHandling) {
    scene->onEnter(registry);

    graphical.keys[graphical_rtype::Key::Space] = true;
    inputManager.update();

    scene->tick_run(registry);

    SUCCEED();
}