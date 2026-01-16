/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** GameResultScene - Victory/Defeat/Draw/Disconnection screen
*/

#ifndef BOMBERMAN_GAMERESULTSCENE_HPP_
#define BOMBERMAN_GAMERESULTSCENE_HPP_

#include "../../Lib/Ecs/Systems/IScene.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"

#include <string>

namespace bomberman {
namespace scene {

enum class GameResultType {
    Victory,
    Defeat,
    Draw,
    Disconnected
};

class GameResultScene : public ecs::scene::IScene {
  public:
    GameResultScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                    InputManager &inputManager, network::INetworkFactory &factory,
                    const std::string &host, GameResultType resultType, uint8_t winnerId = 0);
    ~GameResultScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void render(Registry &registry) override;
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
    uint8_t _winnerId;

    size_t _titleEntity = 0;
    size_t _messageEntity = 0;
    size_t _backButtonEntity = 0;
    size_t _playAgainButtonEntity = 0;
};

} // namespace scene
} // namespace bomberman

#endif /* !BOMBERMAN_GAMERESULTSCENE_HPP_ */
