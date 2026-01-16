/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene - Implementation
*/

#include <iostream>

#include "../Lib/Ecs/Components/Comp_DeltaTime.hpp"
#include "../Lib/Ecs/Systems/Sys_Sound.hpp"
#include "../Lib/Graphical/GraphicalLibrary.hpp"
#include "EntityFactory.hpp"
#include "GameResultScene.hpp"
#include "GameScene.hpp"
#include "../Lib/Graphical/GameSettings.hpp"
#include "MainMenuScene.hpp"

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

GameScene::GameScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                     InputManager &inputManager, network::INetworkFactory &factory,
                     const std::string &host, uint16_t port, const std::string &playerName,
                     uint8_t levelId, int32_t initialScore)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _port(port), _playerName(playerName), _levelId(levelId),
      _currentScore(initialScore) {
    _inputManager.trackKey(Key::Escape);

    // Track keys from settings
    auto &settings = GameSettings::getInstance();
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_UP));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_DOWN));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_LEFT));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_RIGHT));
    _inputManager.trackKey(settings.getKey(GameAction::ACTION_PRIMARY));

    // Also track default keys as fallback
    _inputManager.trackKey('W');
    _inputManager.trackKey('A');
    _inputManager.trackKey('S');
    _inputManager.trackKey('D');
    _inputManager.trackKey(Key::Space);
    _inputManager.trackKey(Key::Up);
    _inputManager.trackKey(Key::Left);
    _inputManager.trackKey(Key::Down);
    _inputManager.trackKey(Key::Right);

    _gameClient = std::make_unique<GameClient>(factory);
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
    _sound_System = std::make_unique<ecs::system::Sound>(_graphical);
}

void GameScene::onEnter(Registry &registry) {
    using namespace ecs::component;

    EntityFactory::createBackground(registry, "Client/Assets/sprites/background.png", 0, 0, 800,
                                    600, -100.0f, -800.0f, 1600.0f, SceneType::Game);
    EntityFactory::createBackground(registry, "Client/Assets/sprites/background.png", 800, 0, 800,
                                    600, -100.0f, -800.0f, 1600.0f, SceneType::Game);

    _gameClient->onEntitySpawn([this](uint32_t entityId, network::payload::EntityType type, float x,
                                      float y) { onEntitySpawn(entityId, type, x, y); });

    _gameClient->onEntityDestroy([this](uint32_t entityId) { onEntityDestroy(entityId); });

    _gameClient->onScoreUpdate(
        [this](uint32_t playerId, int32_t score) { onScoreUpdate(playerId, score); });

    _gameClient->onGameEnd(
        [this](bool victory, int32_t finalScore) { onGameEnd(victory, finalScore); });

    _gameClient->onDisconnect([this]() { onDisconnect(); });

    if (!_gameClient->connect(_host, _port)) {
        std::cerr << "[GameScene] Failed to connect to game server" << std::endl;
        return;
    }
}

void GameScene::onExit(Registry &registry) {
    if (_gameClient) {
        _gameClient->disconnect();
    }
}

void GameScene::tick_run(Registry &registry) {
    float deltaTime = 0.0f;
    auto &dtComponents = registry.get_components<component::DeltaTime>();
    if (dtComponents.size() > 0 && dtComponents[0].has_value()) {
        deltaTime = dtComponents[0]->value;
    }

    handleInput();

    if (_gameClient) {
        _gameClient->setInput(_currentInput);
        _gameClient->update(deltaTime);
    }

    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _lobby.leaveLobby(lobby->id);
        }
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    if (_disconnected) {
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _lobby.leaveLobby(lobby->id);
        }
        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host, GameResultType::Disconnected,
            _currentScore, _levelId));
        return;
    }

    if (_gameEnded) {
        GameResultType resultType = _victory ? GameResultType::Victory : GameResultType::Defeat;
        if (!_victory) {
            const auto *lobby = _lobby.getCurrentLobby();
            if (lobby) {
                _lobby.leaveLobby(lobby->id);
            }
        }
        _sceneManager->switchScene(
            std::make_unique<GameResultScene>(_graphical, _lobby, _inputManager, _factory, _host,
                                              resultType, _currentScore, _levelId));
        return;
    }
}

void GameScene::handleInput() {
    auto &settings = GameSettings::getInstance();

    // Use configured keys from settings
    int keyUp = settings.getKey(GameAction::MOVE_UP);
    int keyDown = settings.getKey(GameAction::MOVE_DOWN);
    int keyLeft = settings.getKey(GameAction::MOVE_LEFT);
    int keyRight = settings.getKey(GameAction::MOVE_RIGHT);
    int keyShoot = settings.getKey(GameAction::ACTION_PRIMARY);

    _currentInput.up = _inputManager.isKeyHeld(keyUp);
    _currentInput.down = _inputManager.isKeyHeld(keyDown);
    _currentInput.left = _inputManager.isKeyHeld(keyLeft);
    _currentInput.right = _inputManager.isKeyHeld(keyRight);
    _currentInput.shoot = _inputManager.isKeyHeld(keyShoot);
}

void GameScene::render(Registry &registry) {
    if (_gameClient && _drawSpriteSystem && _sound_System) {
        auto &gameRegistry = _gameClient->getRegistry();
        _sound_System->tick_run(gameRegistry);
        _drawSpriteSystem->tick_run(gameRegistry);
    }
}

void GameScene::onEntitySpawn(uint32_t entityId, network::payload::EntityType type, float x,
                              float y) {}

void GameScene::onEntityDestroy(uint32_t entityId) {}

void GameScene::onScoreUpdate(uint32_t playerId, int32_t score) {
    if (_gameClient && playerId == _gameClient->getClientId()) {
        _currentScore = score;
    }
}

void GameScene::onGameEnd(bool victory, int32_t finalScore) {
    _gameEnded = true;
    _victory = victory;
    _currentScore = finalScore;
}

void GameScene::onDisconnect() { _disconnected = true; }
} // namespace scene
} // namespace ecs