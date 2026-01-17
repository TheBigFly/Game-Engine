#include <cstring>
#include <gtest/gtest.h>
#include <vector>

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
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/LobbyListScene.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalLLS : public graphical_rtype::GraphicalLibrary {
  public:
    std::pair<unsigned int, unsigned int> getWindowSize() { return {800, 600}; }
    void closeWindow() override {}
    void clear() {}
    void display() {}
    void pollEvents(std::function<void(void)>) {}
    bool isBeingPressed(int) override { return false; }
    bool isMouseButtonPressed(int) override { return false; }
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
};

class MockNetworkFactoryLLS : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientLLS : public LobbyClient {
  public:
    explicit MockLobbyClientLLS(network::INetworkFactory &f) : LobbyClient(f) {}
    std::vector<network::lobby::LobbyData> fakeLobbies;
    const std::vector<network::lobby::LobbyData> &getLobbies() const { return fakeLobbies; }
    void injectLobby(uint8_t id) {}
};

class LobbyListSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalLLS graphical;
    MockNetworkFactoryLLS netFactory;
    LobbyClient lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::LobbyListScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::LobbyListScene(graphical, lobbyClient, inputManager, netFactory,
                                               "127.0.0.1");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(LobbyListSceneTest, DisplayLobbies) {
    scene->onEnter(registry);
    auto &texts = registry.get_components<ecs::component::Text>();
    bool foundNoLobbyText = false;
    for (auto &t : texts) {
        if (t.has_value() && t->content.find("No lobbies") != std::string::npos) {
            foundNoLobbyText = true;
            break;
        }
    }
    EXPECT_TRUE(foundNoLobbyText);
}

TEST_F(LobbyListSceneTest, RefreshButton) {
    scene->onEnter(registry);
    inputManager.trackKey('R');
    SUCCEED();
}