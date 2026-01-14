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
    void onGameEnd(bool victory, int32_t finalScore);
    void onDisconnect();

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

    uint8_t _levelId = 1;
};
} // namespace scene
} // namespace ecs

#endif /* !GAMESCENE_HPP_ */
