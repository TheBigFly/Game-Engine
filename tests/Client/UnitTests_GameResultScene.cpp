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
#include "../../R-type/Client/GameResultScene.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalGR : public graphical_rtype::GraphicalLibrary {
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

class MockNetworkFactoryGR : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientGR : public LobbyClient {
  public:
    explicit MockLobbyClientGR(network::INetworkFactory &f) : LobbyClient(f) {}
};

class GameResultSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalGR graphical;
    MockNetworkFactoryGR netFactory;
    MockLobbyClientGR lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::GameResultScene *sceneVictory;
    ecs::scene::GameResultScene *sceneDefeat;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        sceneVictory =
            new ecs::scene::GameResultScene(graphical, lobbyClient, inputManager, netFactory,
                                            "127.0.0.1", ecs::scene::GameResultType::Victory, 1000);
        sceneDefeat =
            new ecs::scene::GameResultScene(graphical, lobbyClient, inputManager, netFactory,
                                            "127.0.0.1", ecs::scene::GameResultType::Defeat, 0);

        sceneVictory->setSceneManager(sceneManager);
        sceneDefeat->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete sceneVictory;
        delete sceneDefeat;
        delete sceneManager;
    }
};

TEST_F(GameResultSceneTest, DisplayVictory) {
    sceneVictory->onEnter(registry);

    auto &texts = registry.get_components<ecs::component::Text>();
    bool foundVictory = false;
    for (auto &t : texts) {
        if (t.has_value() && t->content.find("VICTORY") != std::string::npos) {
            foundVictory = true;
            break;
        }
    }
    EXPECT_TRUE(foundVictory);
}

TEST_F(GameResultSceneTest, DisplayDefeat) {
    sceneDefeat->onEnter(registry);

    auto &texts = registry.get_components<ecs::component::Text>();
    bool foundDefeat = false;
    for (auto &t : texts) {
        if (t.has_value() && t->content.find("DEFEAT") != std::string::npos) {
            foundDefeat = true;
            break;
        }
    }
    EXPECT_TRUE(foundDefeat);
}