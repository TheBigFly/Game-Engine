/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** MainMenuScene - Main menu with lobby connection options
*/

#ifndef BOMBERMAN_MAINMENUSCENE_HPP
#define BOMBERMAN_MAINMENUSCENE_HPP

#include <string>

#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"
#include "../../Lib/Ecs/Systems/IScene.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"

namespace bomberman {
namespace scene {

class MainMenuScene : public ecs::scene::IScene {
  public:
    MainMenuScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                  InputManager &inputManager, network::INetworkFactory &factory,
                  const std::string &host);
    ~MainMenuScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleButtonClicks(Registry &registry);

    graphical_rtype::GraphicalLibrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    SceneManager *_sceneManager = nullptr;

    size_t _titleEntity = 0;
    size_t _createButtonEntity = 0;
    size_t _joinButtonEntity = 0;
    size_t _changeNameButtonEntity = 0;
    size_t _instructionEntity = 0;
    bool _lobbyJoined = false;
};
} // namespace scene
} // namespace bomberman

#endif // BOMBERMAN_MAINMENUSCENE_HPP
