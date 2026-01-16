/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene - Main gameplay scene
*/

#ifndef GAMESCENE_HPP_
#define GAMESCENE_HPP_

#include "../Lib/Ecs/Systems/IScene.hpp"
#include "../Lib/Ecs/Systems/Sys_DrawSprite.hpp"
#include "../Lib/Ecs/Systems/Sys_Sound.hpp"
#include "../Lib/Graphical/GraphicalLibrary.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "GameClient.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "SceneManager.hpp"
#include <memory>
#include <string>

namespace ecs {
namespace scene {

class GameScene : public IScene {
  public:
    GameScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
              InputManager &inputManager, network::INetworkFactory &factory,
              const std::string &host, uint16_t port, const std::string &playerName,
              uint8_t levelId = 1, int32_t initialScore = 0);
    ~GameScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void render(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleInput();

    void onEntitySpawn(uint32_t entityId, network::payload::EntityType type, float x, float y);
    void onEntityDestroy(uint32_t entityId);
    void onScoreUpdate(uint32_t playerId, int32_t score);
    void onGameEnd(bool victory, int32_t finalScore, uint8_t playerCount,
                   uint32_t score1, uint32_t score2, uint32_t score3, uint32_t score4);
    void onDisconnect();
    void onLevelTransition(uint8_t completedLevel, uint8_t nextLevel,
                           uint32_t score1, uint32_t score2, uint32_t score3, uint32_t score4);
    void onReadyStatus(uint8_t playerCount, uint8_t readyCount,
                       bool p1, bool p2, bool p3, bool p4);
    void handleTransitionInput();

    graphical_rtype::GraphicalLibrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    uint16_t _port;
    std::string _playerName;
    SceneManager *_sceneManager = nullptr;

    std::unique_ptr<GameClient> _gameClient;
    std::unique_ptr<ecs::system::DrawSprite> _drawSpriteSystem;
    std::unique_ptr<ecs::system::Sound> _sound_System;

    InputState _currentInput;
    int32_t _currentScore = 0;
    bool _gameEnded = false;
    bool _victory = false;
    bool _disconnected = false;

    // Final scores for ranking
    uint8_t _finalPlayerCount = 0;
    uint32_t _finalScores[4] = {0, 0, 0, 0};

    uint8_t _levelId = 1;

    // Level transition display
    bool _showLevelTransition = false;
    uint8_t _completedLevel = 0;
    uint8_t _nextLevel = 0;
    uint32_t _transitionScores[4] = {0, 0, 0, 0};

    // Ready system
    bool _isReady = false;
    uint8_t _readyPlayerCount = 0;
    uint8_t _totalPlayerCount = 0;
    bool _playerReadyStates[4] = {false, false, false, false};
    int _selectedOption = 0; // 0 = Continue, 1 = Leave
};
} // namespace scene
} // namespace ecs

#endif /* !GAMESCENE_HPP_ */
