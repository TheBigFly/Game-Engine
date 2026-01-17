#include <gtest/gtest.h>
#include <map>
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
#include "../../Lib/Network/Protocol/LobbyTypes.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"
#include "../../R-type/Client/WaitingRoomScene.hpp"

using namespace ecs;

class MockGraphicalWR : public graphical_rtype::GraphicalLibrary {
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

class MockNetworkFactoryWR : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class MockLobbyClientWR : public LobbyClient {
  public:
    explicit MockLobbyClientWR(network::INetworkFactory &f) : LobbyClient(f) {}
    void simulateReceivePacket(const std::vector<uint8_t> &data) { this->onTcpReceive(data); }
    void sendChat(const std::string &) {}
    void launchGame(uint8_t) {}
    void deleteLobby(uint8_t) {}
    const network::lobby::LobbyData *getCurrentLobby() const { return nullptr; }
};

class WaitingRoomSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalWR graphical;
    MockNetworkFactoryWR netFactory;
    MockLobbyClientWR lobbyClient{netFactory};
    InputManager inputManager{graphical};
    ecs::scene::WaitingRoomScene *scene;
    SceneManager *sceneManager;

    void SetUp() override {
        registry.register_component<ecs::component::Button>();
        registry.register_component<ecs::component::Position>();
        registry.register_component<ecs::component::Text>();
        registry.register_component<ecs::component::SceneEntity>();
        registry.register_component<ecs::component::Drawable>();
        registry.register_component<ecs::component::Scrolling>();

        sceneManager = new SceneManager(registry);
        scene = new ecs::scene::WaitingRoomScene(graphical, lobbyClient, inputManager, netFactory,
                                                 "127.0.0.1", "Player1");
        scene->setSceneManager(sceneManager);
    }

    void TearDown() override {
        delete scene;
        delete sceneManager;
    }
};

TEST_F(WaitingRoomSceneTest, Initialization) {
    scene->onEnter(registry);
    auto &texts = registry.get_components<ecs::component::Text>();
    int count = 0;
    for (auto &t : texts)
        if (t.has_value())
            count++;
    EXPECT_GE(count, 5);
}

TEST_F(WaitingRoomSceneTest, ChatFlow) {
    scene->onEnter(registry);

    graphical.keys['C'] = true;
    inputManager.update();
    scene->tick_run(registry);
    graphical.keys['C'] = false;
    inputManager.update();

    graphical.keys['H'] = true;
    inputManager.update();
    scene->tick_run(registry);
    graphical.keys['H'] = false;

    graphical.keys[graphical_rtype::Key::Enter] = true;
    inputManager.update();
    scene->tick_run(registry);

    SUCCEED();
}

TEST_F(WaitingRoomSceneTest, ReceiveChat) {
    scene->onEnter(registry);
    auto packet = network::lobby::ProtocolBuilder::broadcastChat("Bob", "Hello !");
    lobbyClient.simulateReceivePacket(packet.data);
    scene->tick_run(registry);
    auto &texts = registry.get_components<ecs::component::Text>();
    bool foundMsg = false;
    for (auto &t : texts) {
        if (t.has_value() && t->content.find("Bob]: Hello !") != std::string::npos) {
            foundMsg = true;
            break;
        }
    }
    EXPECT_TRUE(foundMsg);
}

TEST_F(WaitingRoomSceneTest, AdminActions) {
    scene->onEnter(registry);

    graphical.keys['L'] = true;
    inputManager.update();
    scene->tick_run(registry);

    graphical.keys[graphical_rtype::Key::Backspace] = true;
    inputManager.update();
    scene->tick_run(registry);

    SUCCEED();
}