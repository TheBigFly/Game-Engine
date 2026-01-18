/*
** EPITECH PROJECT, 2025
** RType
** File description:
** MainMenuScene - Main menu with lobby connection options
*/

#ifndef MAINMENUSCENE_HPP
#define MAINMENUSCENE_HPP

#include <string>

#include "Ecs/Systems/IScene.hpp"
// #include "../../Lib/Graphical/GraphicalLibrary.hpp"
// #include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"

namespace ecs {
namespace scene {

class MainMenuScene : public IScene {
  public:
    MainMenuScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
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

    graphical_rtype::IGraphicalLIbrary &_graphical;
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
} // namespace ecs

#endif // MAINMENUSCENE_HPP