/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameResultScene - Victory/Defeat/Disconnection screen
*/

#ifndef GAMERESULTSCENE_HPP
#define GAMERESULTSCENE_HPP

#include <string>

#include "../Lib/Ecs/Systems/IScene.hpp"
#include "../Lib/Graphical/GraphicalLibrary.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "SceneManager.hpp"

namespace ecs {
namespace scene {

enum class GameResultType { Victory, Defeat, Disconnected };

class GameResultScene : public IScene {
  public:
    GameResultScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                    InputManager &inputManager, network::INetworkFactory &factory,
                    const std::string &host, GameResultType resultType, int32_t finalScore);
    ~GameResultScene() override = default;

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

    GameResultType _resultType;
    int32_t _finalScore;

    size_t _titleEntity = 0;
    size_t _scoreEntity = 0;
    size_t _messageEntity = 0;
    size_t _backButtonEntity = 0;
};
} // namespace scene
} // namespace ecs

#endif // GAMERESULTSCENE_HPP
