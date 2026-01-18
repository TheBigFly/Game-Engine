/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene - Implementation
*/

#include <iostream>

#include "Ecs/Components/Comp_DeltaTime.hpp"
#include "Ecs/Components/Comp_Sound.hpp"
#include "Ecs/Components/Comp_UIOverlay.hpp"
#include "Ecs/Systems/Sys_Sound.hpp"
#include "Ecs/Systems/UIOverlayFactory.hpp"
#include "EntityFactory.hpp"
#include "GameResultScene.hpp"
#include "GameScene.hpp"
#include "Graphical/GameSettings.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "MainMenuScene.hpp"

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

GameScene::GameScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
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
    _inputManager.trackKey(settings.getKey(GameAction::ACTION_SECONDARY));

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
    _inputManager.trackKey(Key::LShift);
    _inputManager.trackKey(Key::RShift);
    _inputManager.trackKey(Key::Enter);
    _inputManager.trackMouseButton(0);

    _gameClient = std::make_unique<GameClient>(factory);
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
    _sound_System = std::make_unique<ecs::system::Sound>(_graphical);
    _drawUISystem = std::make_unique<ecs::system::DrawUI>(_graphical);
    _uiInputSystem = std::make_unique<ecs::system::UIInput>(_graphical, _inputManager);
}

void GameScene::onEnter(Registry &registry) {
    using namespace ecs::component;

    // Register UI components
    registry.register_component<UIOverlay>();

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -100.0f, -800.0f, 1600.0f, SceneType::Game);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -100.0f, -800.0f, 1600.0f, SceneType::Game);

    _pauseOverlayEntity = factory::UIOverlayFactory::createPauseMenuOverlay(registry);
    _respawnOverlayEntity = factory::UIOverlayFactory::createRespawnOverlay(registry);
    _transitionOverlayEntity = factory::UIOverlayFactory::createLevelTransitionOverlay(registry);
    _soundEntity = EntityFactory::createSoundEntity(registry, component::SceneType::Game);

    _gameClient->onEntitySpawn([this](uint32_t entityId, network::payload::EntityType type, float x,
                                      float y) { onEntitySpawn(entityId, type, x, y); });

    _gameClient->onEntityDestroy([this](uint32_t entityId) { onEntityDestroy(entityId); });

    _gameClient->onScoreUpdate(
        [this](uint32_t playerId, int32_t score) { onScoreUpdate(playerId, score); });

    _gameClient->onGameEnd([this](bool victory, int32_t finalScore, uint8_t playerCount,
                                  uint32_t score1, uint32_t score2, uint32_t score3,
                                  uint32_t score4, bool isEndlessMode, uint32_t waveReached,
                                  float survivalTime) {
        onGameEnd(victory, finalScore, playerCount, score1, score2, score3, score4, isEndlessMode,
                  waveReached, survivalTime);
    });

    _gameClient->onDisconnect([this]() { onDisconnect(); });

    _gameClient->onLevelTransition([this](uint8_t completedLevel, uint8_t nextLevel,
                                          uint32_t score1, uint32_t score2, uint32_t score3,
                                          uint32_t score4) {
        onLevelTransition(completedLevel, nextLevel, score1, score2, score3, score4);
    });

    _gameClient->onReadyStatus(
        [this](uint8_t playerCount, uint8_t readyCount, bool p1, bool p2, bool p3, bool p4) {
            onReadyStatus(playerCount, readyCount, p1, p2, p3, p4);
        });

    _gameClient->onGameStart([this, &registry](uint8_t levelId) {
        _showLevelTransition = false;
        _levelId = levelId;
        // Hide transition overlay via ECS
        updateOverlayVisibility(registry, _transitionOverlayEntity, false);
    });

    _gameClient->onRespawnCountdown([this, &registry](float timeRemaining, float totalTime) {
        onRespawnCountdown(registry, timeRemaining, totalTime);
    });

    _gameClient->onEndlessInfo([this](uint32_t waveNumber, float survivalTime,
                                      float difficultyMultiplier, bool bossActive) {
        onEndlessInfo(waveNumber, survivalTime, difficultyMultiplier, bossActive);
    });

    _graphical.play_music("R-type/Client/Assets/sounds/R-type_music.ogg");
    if (!_gameClient->connect(_host, _port)) {
        std::cerr << "[GameScene] Failed to connect to game server" << std::endl;
        return;
    }
}

void GameScene::onExit(Registry &registry) {
    if (_gameClient) {
        _graphical.stop_music();
        _gameClient->disconnect();
    }
}

void GameScene::tick_run(Registry &registry) {
    float deltaTime = 0.0f;
    auto &dtComponents = registry.get_components<component::DeltaTime>();
    if (dtComponents.size() > 0 && dtComponents[0].has_value()) {
        deltaTime = dtComponents[0]->value;
    }

    // Handle pause menu toggle with ESC
    if (_inputManager.isKeyJustPressed(Key::Escape) && !_showLevelTransition) {
        _showPauseMenu = !_showPauseMenu;
        _pauseMenuSelection = 0;
        updateOverlayVisibility(registry, _pauseOverlayEntity, _showPauseMenu);
        requestSound(registry, component::Sound_type::KEY);
    }

    if (_showPauseMenu) {
        handlePauseMenu(registry);
        if (_gameClient) {
            _gameClient->update(deltaTime);
        }
        return;
    }

    if (_showLevelTransition) {
        handleTransitionInput(registry);
    } else {
        handleInput();
    }

    if (_gameClient) {
        if (!_showLevelTransition) {
            _gameClient->setInput(_currentInput);
        }
        _gameClient->update(deltaTime);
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
        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host, resultType, _currentScore, _levelId,
            _finalPlayerCount, _finalScores[0], _finalScores[1], _finalScores[2], _finalScores[3],
            _isEndlessMode, _finalWaveReached, _finalSurvivalTime));
        return;
    }
}

void GameScene::handleInput() {
    auto &settings = GameSettings::getInstance();

    int upKey = settings.getKey(GameAction::MOVE_UP);
    int downKey = settings.getKey(GameAction::MOVE_DOWN);
    int leftKey = settings.getKey(GameAction::MOVE_LEFT);
    int rightKey = settings.getKey(GameAction::MOVE_RIGHT);
    int shootKey = settings.getKey(GameAction::ACTION_PRIMARY);
    int podKey = settings.getKey(GameAction::ACTION_SECONDARY);

    _currentInput.up = _inputManager.isKeyHeld(upKey) || _inputManager.isKeyHeld('W') ||
                       _inputManager.isKeyHeld(Key::Up);
    _currentInput.down = _inputManager.isKeyHeld(downKey) || _inputManager.isKeyHeld('S') ||
                         _inputManager.isKeyHeld(Key::Down);
    _currentInput.left = _inputManager.isKeyHeld(leftKey) || _inputManager.isKeyHeld('A') ||
                         _inputManager.isKeyHeld(Key::Left);
    _currentInput.right = _inputManager.isKeyHeld(rightKey) || _inputManager.isKeyHeld('D') ||
                          _inputManager.isKeyHeld(Key::Right);
    _currentInput.shoot = _inputManager.isKeyHeld(shootKey) || _inputManager.isKeyHeld(Key::Space);
    _currentInput.attachPod = _inputManager.isKeyJustPressed(podKey);
}

void GameScene::render(Registry &registry) {
    if (_gameClient && _drawSpriteSystem && _sound_System) {
        auto &gameRegistry = _gameClient->getRegistry();
        _sound_System->tick_run(gameRegistry);
        _drawSpriteSystem->tick_run(gameRegistry);
    }

    // Render UI overlays via ECS system
    if (_drawUISystem) {
        _drawUISystem->tick_run(registry);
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

void GameScene::onGameEnd(bool victory, int32_t finalScore, uint8_t playerCount, uint32_t score1,
                          uint32_t score2, uint32_t score3, uint32_t score4, bool isEndlessMode,
                          uint32_t waveReached, float survivalTime) {
    _gameEnded = true;
    _victory = victory;
    _currentScore = finalScore;
    _finalPlayerCount = playerCount;
    _finalScores[0] = score1;
    _finalScores[1] = score2;
    _finalScores[2] = score3;
    _finalScores[3] = score4;
    _isEndlessMode = isEndlessMode;
    _finalWaveReached = waveReached;
    _finalSurvivalTime = survivalTime;
}

void GameScene::onDisconnect() { _disconnected = true; }

void GameScene::onLevelTransition(uint8_t completedLevel, uint8_t nextLevel, uint32_t score1,
                                  uint32_t score2, uint32_t score3, uint32_t score4) {
    _showLevelTransition = true;
    _completedLevel = completedLevel;
    _nextLevel = nextLevel;
    _transitionScores[0] = score1;
    _transitionScores[1] = score2;
    _transitionScores[2] = score3;
    _transitionScores[3] = score4;
    _isReady = false;
    _selectedOption = 0;
    _playerReadyStates[0] = false;
    _playerReadyStates[1] = false;
    _playerReadyStates[2] = false;
    _playerReadyStates[3] = false;
    _readyPlayerCount = 0;
}

void GameScene::onReadyStatus(uint8_t playerCount, uint8_t readyCount, bool p1, bool p2, bool p3,
                              bool p4) {
    _totalPlayerCount = playerCount;
    _readyPlayerCount = readyCount;
    _playerReadyStates[0] = p1;
    _playerReadyStates[1] = p2;
    _playerReadyStates[2] = p3;
    _playerReadyStates[3] = p4;
}

void GameScene::handleTransitionInput(Registry &registry) {
    // Update transition overlay data
    std::array<uint32_t, 4> scores = {_transitionScores[0], _transitionScores[1],
                                      _transitionScores[2], _transitionScores[3]};
    std::array<bool, 4> readyStates = {_playerReadyStates[0], _playerReadyStates[1],
                                       _playerReadyStates[2], _playerReadyStates[3]};
    factory::UIOverlayFactory::updateLevelTransitionOverlay(
        registry, _transitionOverlayEntity, _completedLevel, _nextLevel, _totalPlayerCount,
        _readyPlayerCount, scores, readyStates, _isReady);

    updateOverlayVisibility(registry, _transitionOverlayEntity, true);

    auto &overlays = registry.get_components<component::UIOverlay>();
    if (_transitionOverlayEntity >= overlays.size() ||
        !overlays[_transitionOverlayEntity].has_value())
        return;

    auto &overlay = *overlays[_transitionOverlayEntity];

    // Handle mouse hover
    auto mousePos = _graphical.getMousePosition();
    int mouseX = mousePos.first;
    int mouseY = mousePos.second;

    for (size_t i = 0; i < overlay.buttons.size(); ++i) {
        auto &btn = overlay.buttons[i];
        bool hover = (mouseX >= btn.x && mouseX <= btn.x + btn.width && mouseY >= btn.y &&
                      mouseY <= btn.y + btn.height);
        if (hover && !_isReady) {
            overlay.selectedButtonIndex = static_cast<int>(i);
        }
    }

    _selectedOption = overlay.selectedButtonIndex;

    // Keyboard navigation
    if (_inputManager.isKeyJustPressed(Key::Up) || _inputManager.isKeyJustPressed('W')) {
        if (_selectedOption > 0 && !_isReady) {
            _selectedOption--;
            overlay.selectedButtonIndex = _selectedOption;
            requestSound(registry, component::Sound_type::KEY);
        }
    }
    if (_inputManager.isKeyJustPressed(Key::Down) || _inputManager.isKeyJustPressed('S')) {
        if (_selectedOption < 1 && !_isReady) {
            _selectedOption++;
            overlay.selectedButtonIndex = _selectedOption;
            requestSound(registry, component::Sound_type::KEY);
        }
    }

    // Confirm selection
    if (_inputManager.isKeyJustPressed(Key::Enter) || _inputManager.isKeyJustPressed(Key::Space) ||
        _inputManager.isMouseButtonJustPressed(0)) {
        if (_selectedOption == 0) {
            if (!_isReady) {
                _isReady = true;
                overlay.isLocalPlayerReady = true;
                if (_gameClient) {
                    _gameClient->sendReady(true);
                }
                requestSound(registry, component::Sound_type::KEY);
            }
        } else if (_selectedOption == 1) {
            if (_gameClient) {
                _gameClient->sendLeave();
            }
            const auto *lobby = _lobby.getCurrentLobby();
            if (lobby) {
                _lobby.leaveLobby(lobby->id);
            }
            _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
    }

    // Cancel ready
    if (_inputManager.isKeyJustPressed(Key::Escape) && _isReady) {
        _isReady = false;
        overlay.isLocalPlayerReady = false;
        if (_gameClient) {
            _gameClient->sendReady(false);
        }
    }
}

void GameScene::onRespawnCountdown(Registry &registry, float timeRemaining, float totalTime) {
    if (timeRemaining <= 0.0f) {
        _isDead = false;
        _respawnTimeRemaining = 0.0f;
        _respawnTotalTime = 0.0f;
        updateOverlayVisibility(registry, _respawnOverlayEntity, false);
    } else {
        _isDead = true;
        _respawnTimeRemaining = timeRemaining;
        _respawnTotalTime = totalTime;
        updateOverlayVisibility(registry, _respawnOverlayEntity, true);
        factory::UIOverlayFactory::updateRespawnOverlay(registry, _respawnOverlayEntity,
                                                        timeRemaining, totalTime);
    }
}

void GameScene::onEndlessInfo(uint32_t waveNumber, float survivalTime, float difficultyMultiplier,
                              bool bossActive) {
    _endlessWaveNumber = waveNumber;
    _endlessSurvivalTime = survivalTime;
    _endlessDifficulty = difficultyMultiplier;
    _endlessBossActive = bossActive;
}

void GameScene::handlePauseMenu(Registry &registry) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    if (_pauseOverlayEntity >= overlays.size() || !overlays[_pauseOverlayEntity].has_value())
        return;

    auto &overlay = *overlays[_pauseOverlayEntity];

    // Handle mouse hover
    auto mousePos = _graphical.getMousePosition();
    int mouseX = mousePos.first;
    int mouseY = mousePos.second;

    for (size_t i = 0; i < overlay.buttons.size(); ++i) {
        auto &btn = overlay.buttons[i];
        bool hover = (mouseX >= btn.x && mouseX <= btn.x + btn.width && mouseY >= btn.y &&
                      mouseY <= btn.y + btn.height);
        if (hover) {
            overlay.selectedButtonIndex = static_cast<int>(i);
        }
    }

    _pauseMenuSelection = overlay.selectedButtonIndex;

    // Keyboard navigation
    if (_inputManager.isKeyJustPressed(Key::Up) || _inputManager.isKeyJustPressed('W')) {
        if (_pauseMenuSelection > 0) {
            _pauseMenuSelection--;
            overlay.selectedButtonIndex = _pauseMenuSelection;
            requestSound(registry, component::Sound_type::KEY);
        }
    }
    if (_inputManager.isKeyJustPressed(Key::Down) || _inputManager.isKeyJustPressed('S')) {
        if (_pauseMenuSelection < 1) {
            _pauseMenuSelection++;
            overlay.selectedButtonIndex = _pauseMenuSelection;
            requestSound(registry, component::Sound_type::KEY);
        }
    }

    // Selection
    bool select = _inputManager.isKeyJustPressed(Key::Enter) ||
                  _inputManager.isKeyJustPressed(Key::Space) ||
                  _inputManager.isMouseButtonJustPressed(0);

    if (select) {
        if (_pauseMenuSelection == 0) {
            // Resume
            _showPauseMenu = false;
            updateOverlayVisibility(registry, _pauseOverlayEntity, false);
            requestSound(registry, component::Sound_type::KEY);
        } else if (_pauseMenuSelection == 1) {
            // Quit
            requestSound(registry, component::Sound_type::KEY);
            const auto *lobby = _lobby.getCurrentLobby();
            if (lobby) {
                _lobby.leaveLobby(lobby->id);
            }
            _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
    }
}

void GameScene::updateOverlayVisibility(Registry &registry, size_t entityId, bool visible) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    if (entityId < overlays.size() && overlays[entityId].has_value()) {
        overlays[entityId]->isVisible = visible;
    }
}

void GameScene::requestSound(Registry &registry, component::Sound_type soundType) {
    EntityFactory::requestSound(registry, _soundEntity, soundType);
}

} // namespace scene
} // namespace ecs
