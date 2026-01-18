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
#include "../../Lib/Ecs/Components/Comp_Sound.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Components/Comp_UIOverlay.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../R-type/Client/GameScene.hpp"
#include "../../R-type/Client/InputManager.hpp"
#include "../../R-type/Client/SceneManager.hpp"

using namespace ecs;

class MockGraphicalGS : public graphical_rtype::IGraphicalLIbrary {
  public:
    std::map<int, bool> keys;

    void createWindow(int, int, std::string) override {}
    void display_game_window() override {}
    void clearWindow() override {}
    void closeWindow() override {}
    bool isOpen() const override { return true; }
    std::pair<int, int> getWindowSize() override { return {800, 600}; }
    void pollEvents() override {}
    bool isBeingPressed(int key) override { return keys[key]; }
    bool isMouseButtonPressed(int) override { return false; }
    std::pair<int, int> getMousePosition() override { return {0, 0}; }
    void drawSprite(std::string, float, float, int, int, int, int, int, int, float, int, int,
                    float) override {}
    void drawBackground(const std::string &, float, float, int, int) override {}
    void drawText(std::string, float, float, float, int, int, int) override {}
    void drawRectangle(float, float, float, float, int, int, int, int) override {}
    void playShoot() override {}
    void playBomb() override {}
    void playKey() override {}
    void play_music(std::string) override {}
    void stop_music() override {}
    void soundUpdate() override {}
};

class MockNetworkFactoryGS : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class GameSceneTest : public ::testing::Test {
  protected:
    Registry registry;
    MockGraphicalGS graphical;
    MockNetworkFactoryGS netFactory;
    LobbyClient lobbyClient{netFactory};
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
        registry.register_component<ecs::component::UIOverlay>();
        registry.register_component<ecs::component::Sound>();
        registry.register_component<ecs::component::Velocity>();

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

TEST_F(GameSceneTest, InitializationAndConnect) { EXPECT_NO_THROW(scene->onEnter(registry)); }

TEST_F(GameSceneTest, InputHandling) {
    scene->onEnter(registry);
    graphical.keys[graphical_rtype::Key::Space] = true;
    inputManager.update();
    EXPECT_NO_THROW(scene->tick_run(registry));
}