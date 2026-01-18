/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameResultScene - Victory/Defeat/Disconnection screen
*/

#ifndef GAMERESULTSCENE_HPP
#define GAMERESULTSCENE_HPP

#include <string>

#include "Ecs/Systems/IScene.hpp"
// #include "../../Lib/Graphical/GraphicalLibrary.hpp"
// #include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"
#include "WaitingRoomScene.hpp"

namespace ecs {
namespace scene {

enum class GameResultType { Victory, Defeat, Disconnected };

class GameResultScene : public IScene {
  public:
    GameResultScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                    InputManager &inputManager, network::INetworkFactory &factory,
                    const std::string &host, GameResultType resultType, int32_t finalScore,
                    uint8_t currentLevel = 1, uint8_t playerCount = 1, uint32_t score1 = 0,
                    uint32_t score2 = 0, uint32_t score3 = 0, uint32_t score4 = 0,
                    bool isEndlessMode = false, uint32_t waveReached = 0,
                    float survivalTime = 0.0f);
    ~GameResultScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleButtonClicks(Registry &registry);
    void startNextLevel();

    graphical_rtype::IGraphicalLIbrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    SceneManager *_sceneManager = nullptr;

    GameResultType _resultType;
    int32_t _finalScore;
    uint8_t _currentLevel;
    uint8_t _playerCount = 1;
    uint32_t _playerScores[4] = {0, 0, 0, 0};

    size_t _titleEntity = 0;
    size_t _scoreEntity = 0;
    size_t _messageEntity = 0;
    size_t _backButtonEntity = 0;
    size_t _lobbyButtonEntity = 0;
    size_t _nextLevelButtonEntity = 0;

    bool _shouldStartNextGame = false;
    bool _waitingForNextLevel = false;
    uint16_t _nextGamePort = 0;
    uint8_t _nextLevelId = 1;

    bool _isEndlessMode = false;
    uint32_t _waveReached = 0;
    float _survivalTime = 0.0f;
    size_t _loadingTextEntity = 0;
};
} // namespace scene
} // namespace ecs

#endif // GAMERESULTSCENE_HPP
