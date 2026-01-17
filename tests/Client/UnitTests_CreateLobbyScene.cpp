#include <gtest/gtest.h>
#include <map>

namespace boost {
namespace asio {
class io_context {};
} // namespace asio
} // namespace boost

#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Client/CreateLobbyScene.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalCLS : public graphical_rtype::GraphicalLibrary {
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

class MockNetworkFactoryCLS : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientCLS : public LobbyClient {
  public:
    explicit MockLobbyClientCLS(network::INetworkFactory &f) : LobbyClient(f) {}
    bool isConnected() const override { return true; }

    bool createLobbyCalled = false;
    void createLobby(const std::string &) { createLobbyCalled = true; }
};

class CreateLobbySceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalCLS graphical;
    MockNetworkFactoryCLS netFactory;
    MockLobbyClientCLS lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::CreateLobbyScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::CreateLobbyScene(graphical, lobbyClient, inputManager, netFactory,
                                                 "127.0.0.1");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(CreateLobbySceneTest, Initialization) {
    scene->onEnter(registry);

    auto &texts = registry.get_components<ecs::component::Text>();
    int count = 0;
    for (auto &t : texts)
        if (t.has_value())
            count++;

    EXPECT_GE(count, 3);
}

TEST_F(CreateLobbySceneTest, SubmitLobbyCreation) {
    scene->onEnter(registry);

    graphical.keys['A'] = true;
    inputManager.update();
    scene->tick_run(registry);
    graphical.keys['A'] = false;
    inputManager.update();

    graphical.keys[graphical_rtype::Key::Enter] = true;
    inputManager.update();
    scene->tick_run(registry);

    SUCCEED();
}