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
#include "../../R-type/Client/ChangeNameScene.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalCN : public graphical_rtype::GraphicalLibrary {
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

class MockNetworkFactoryCN : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientCN : public LobbyClient {
  public:
    explicit MockLobbyClientCN(network::INetworkFactory &f) : LobbyClient(f) {}
    bool isConnected() const override { return true; }

    void setPlayerName(const std::string &name) { /* Mock */
    }
};

class ChangeNameSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalCN graphical;
    MockNetworkFactoryCN netFactory;
    MockLobbyClientCN lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::ChangeNameScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::ChangeNameScene(graphical, lobbyClient, inputManager, netFactory,
                                                "127.0.0.1", "OldName");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(ChangeNameSceneTest, Initialization) {
    scene->onEnter(registry);

    auto &texts = registry.get_components<ecs::component::Text>();
    int count = 0;
    for (auto &t : texts)
        if (t.has_value())
            count++;

    EXPECT_GE(count, 4);
}

TEST_F(ChangeNameSceneTest, EnterKeySubmit) {
    scene->onEnter(registry);
    graphical.keys[graphical_rtype::Key::Enter] = true;
    inputManager.update();

    scene->tick_run(registry);

    graphical.keys[graphical_rtype::Key::Enter] = false;
    inputManager.update();

    SUCCEED();
}