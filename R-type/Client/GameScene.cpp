/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene - Implementation
*/

#include <iostream>

#include "Ecs/Components/Comp_DeltaTime.hpp"
#include "Ecs/Systems/Sys_Sound.hpp"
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

    _inputManager.trackKey(settings.getKey(GameAction::ACTION_SECONDARY)); // Pod control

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
}

void GameScene::onEnter(Registry &registry) {
    using namespace ecs::component;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -100.0f, -800.0f, 1600.0f, SceneType::Game);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -100.0f, -800.0f, 1600.0f, SceneType::Game);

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

    _gameClient->onGameStart([this](uint8_t levelId) {
        _showLevelTransition = false;
        _levelId = levelId;
    });

    _gameClient->onRespawnCountdown([this](float timeRemaining, float totalTime) {
        onRespawnCountdown(timeRemaining, totalTime);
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
        _pauseMenuSelection = 0; // Reset to Resume
        _graphical.playKey();
    }

    if (_showPauseMenu) {
        handlePauseMenu();
        // Still update network to stay connected
        if (_gameClient) {
            _gameClient->update(deltaTime);
        }
        return;
    }

    if (_showLevelTransition) {
        handleTransitionInput();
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
        // Don't leave lobby on defeat - player may want to return to lobby
        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host, resultType, _currentScore, _levelId,
            _finalPlayerCount, _finalScores[0], _finalScores[1], _finalScores[2], _finalScores[3],
            _isEndlessMode, _finalWaveReached, _finalSurvivalTime));
        return;
    }
}

void GameScene::handleInput() {
    auto &settings = GameSettings::getInstance();

    // Movement (check custom key + default keys)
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

    // Draw pause menu overlay
    if (_showPauseMenu) {
        renderPauseMenu();
        return;
    }

    // Draw respawn countdown overlay if player is dead
    if (_isDead && !_showLevelTransition) {
        renderRespawnOverlay();
    }

    if (_showLevelTransition) {
        _graphical.drawRectangle(0, 0, 800, 600, 0, 0, 0, 200);
        std::string title = "LEVEL " + std::to_string(_completedLevel) + " COMPLETE!";
        _graphical.drawText(title, 200, 50, 1.5f, 255, 255, 0);
        _graphical.drawText("SCORES", 100, 120, 1.2f, 255, 255, 255);

        int yOffset = 160;
        for (int i = 0; i < static_cast<int>(_totalPlayerCount); ++i) {
            std::string readyIndicator = _playerReadyStates[i] ? "[READY]" : "[...]";
            std::string playerScore = "Player " + std::to_string(i + 1) + ": " +
                                      std::to_string(_transitionScores[i]) + " " + readyIndicator;
            int r = _playerReadyStates[i] ? 0 : 255;
            int g = _playerReadyStates[i] ? 255 : 255;
            int b = _playerReadyStates[i] ? 0 : 255;
            _graphical.drawText(playerScore, 100, yOffset, 1.0f, r, g, b);
            yOffset += 35;
        }

        std::string readyText = std::to_string(_readyPlayerCount) + "/" +
                                std::to_string(_totalPlayerCount) + " players ready";
        _graphical.drawText(readyText, 100, yOffset + 20, 0.9f, 200, 200, 200);
        _graphical.drawText("Choose an option:", 450, 180, 1.0f, 255, 255, 255);
        constexpr int BTN_X = 430;
        constexpr int BTN_WIDTH = 220;
        constexpr int BTN_HEIGHT = 40;
        constexpr int CONTINUE_Y = 220;
        constexpr int LEAVE_Y = 270;
        bool continueSelected = (_selectedOption == 0);
        if (continueSelected) {
            _graphical.drawRectangle(BTN_X, CONTINUE_Y, BTN_WIDTH, BTN_HEIGHT, 80, 80, 0, 180);
        } else {
            _graphical.drawRectangle(BTN_X, CONTINUE_Y, BTN_WIDTH, BTN_HEIGHT, 40, 40, 40, 150);
        }
        std::string continueText = "CONTINUE";
        _graphical.drawText(continueText, BTN_X + 40, CONTINUE_Y + 5, 1.2f,
                            continueSelected ? 255 : 150, continueSelected ? 255 : 150,
                            continueSelected ? 0 : 150);
        bool leaveSelected = (_selectedOption == 1);
        if (leaveSelected) {
            _graphical.drawRectangle(BTN_X, LEAVE_Y, BTN_WIDTH, BTN_HEIGHT, 80, 30, 30, 180);
        } else {
            _graphical.drawRectangle(BTN_X, LEAVE_Y, BTN_WIDTH, BTN_HEIGHT, 40, 40, 40, 150);
        }
        std::string leaveText = "LEAVE";
        _graphical.drawText(leaveText, BTN_X + 65, LEAVE_Y + 5, 1.2f, leaveSelected ? 255 : 150,
                            leaveSelected ? 100 : 150, leaveSelected ? 100 : 150);
        _graphical.drawText("Click or use UP/DOWN + ENTER", 280, 520, 0.7f, 180, 180, 180);
        std::string yourStatus = _isReady ? "You are READY!" : "Press ENTER to confirm";
        _graphical.drawText(yourStatus, 300, 480, 0.9f, _isReady ? 0 : 255, _isReady ? 255 : 255,
                            _isReady ? 0 : 0);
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

void GameScene::handleTransitionInput() {
    constexpr int BTN_X = 430;
    constexpr int BTN_WIDTH = 220;
    constexpr int BTN_HEIGHT = 40;
    constexpr int CONTINUE_Y = 220;
    constexpr int LEAVE_Y = 270;

    auto mousePos = _graphical.getMousePosition();
    int mouseX = mousePos.first;
    int mouseY = mousePos.second;

    bool hoverContinue = (mouseX >= BTN_X && mouseX <= BTN_X + BTN_WIDTH && mouseY >= CONTINUE_Y &&
                          mouseY <= CONTINUE_Y + BTN_HEIGHT);
    bool hoverLeave = (mouseX >= BTN_X && mouseX <= BTN_X + BTN_WIDTH && mouseY >= LEAVE_Y &&
                       mouseY <= LEAVE_Y + BTN_HEIGHT);

    if (!_isReady) {
        if (hoverContinue && _selectedOption != 0) {
            _selectedOption = 0;
        } else if (hoverLeave && _selectedOption != 1) {
            _selectedOption = 1;
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Up) || _inputManager.isKeyJustPressed('W')) {
        if (_selectedOption > 0 && !_isReady) {
            _selectedOption--;
            _graphical.playKey();
        }
    }
    if (_inputManager.isKeyJustPressed(Key::Down) || _inputManager.isKeyJustPressed('S')) {
        if (_selectedOption < 1 && !_isReady) {
            _selectedOption++;
            _graphical.playKey();
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Enter) || _inputManager.isKeyJustPressed(Key::Space)) {
        if (_selectedOption == 0) {
            if (!_isReady) {
                _isReady = true;
                if (_gameClient) {
                    _gameClient->sendReady(true);
                }
                _graphical.playKey();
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

    if (_inputManager.isMouseButtonJustPressed(0)) {
        if (hoverContinue && !_isReady) {
            _isReady = true;
            if (_gameClient) {
                _gameClient->sendReady(true);
            }
            _graphical.playKey();
        } else if (hoverLeave) {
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

    if (_inputManager.isKeyJustPressed(Key::Escape) && _isReady) {
        _isReady = false;
        if (_gameClient) {
            _gameClient->sendReady(false);
        }
    }
}

void GameScene::onRespawnCountdown(float timeRemaining, float totalTime) {
    if (timeRemaining <= 0.0f) {
        _isDead = false;
        _respawnTimeRemaining = 0.0f;
        _respawnTotalTime = 0.0f;
    } else {
        _isDead = true;
        _respawnTimeRemaining = timeRemaining;
        _respawnTotalTime = totalTime;
    }
}

void GameScene::onEndlessInfo(uint32_t waveNumber, float survivalTime, float difficultyMultiplier,
                              bool bossActive) {
    _endlessWaveNumber = waveNumber;
    _endlessSurvivalTime = survivalTime;
    _endlessDifficulty = difficultyMultiplier;
    _endlessBossActive = bossActive;
}

void GameScene::renderRespawnOverlay() {
    // Semi-transparent dark overlay
    _graphical.drawRectangle(0, 0, 800, 600, 0, 0, 0, 180);

    // "YOU DIED" text
    _graphical.drawText("YOU DIED", 280, 200, 2.0f, 255, 50, 50);

    // Respawn countdown
    int secondsLeft = static_cast<int>(_respawnTimeRemaining) + 1;
    std::string countdownText = "Respawning in " + std::to_string(secondsLeft) + "s";
    _graphical.drawText(countdownText, 280, 280, 1.2f, 255, 255, 255);

    // Progress bar
    constexpr int BAR_X = 250;
    constexpr int BAR_Y = 330;
    constexpr int BAR_WIDTH = 300;
    constexpr int BAR_HEIGHT = 20;

    // Background bar
    _graphical.drawRectangle(BAR_X, BAR_Y, BAR_WIDTH, BAR_HEIGHT, 50, 50, 50, 255);

    // Progress fill
    float progress = 1.0f - (_respawnTimeRemaining / _respawnTotalTime);
    int fillWidth = static_cast<int>(BAR_WIDTH * progress);
    if (fillWidth > 0) {
        _graphical.drawRectangle(BAR_X, BAR_Y, fillWidth, BAR_HEIGHT, 0, 200, 0, 255);
    }

    // Hint text
    _graphical.drawText("Your team is still fighting!", 260, 380, 0.8f, 180, 180, 180);
}

void GameScene::handlePauseMenu() {
    // Navigation with keyboard
    if (_inputManager.isKeyJustPressed(Key::Up) || _inputManager.isKeyJustPressed('W')) {
        if (_pauseMenuSelection > 0) {
            _pauseMenuSelection--;
            _graphical.playKey();
        }
    }
    if (_inputManager.isKeyJustPressed(Key::Down) || _inputManager.isKeyJustPressed('S')) {
        if (_pauseMenuSelection < 1) {
            _pauseMenuSelection++;
            _graphical.playKey();
        }
    }

    // Mouse hover detection
    constexpr int BTN_X = 300;
    constexpr int BTN_WIDTH = 200;
    constexpr int BTN_HEIGHT = 50;
    constexpr int RESUME_Y = 250;
    constexpr int QUIT_Y = 320;

    auto mousePos = _graphical.getMousePosition();
    int mouseX = mousePos.first;
    int mouseY = mousePos.second;

    bool hoverResume = (mouseX >= BTN_X && mouseX <= BTN_X + BTN_WIDTH && mouseY >= RESUME_Y &&
                        mouseY <= RESUME_Y + BTN_HEIGHT);
    bool hoverQuit = (mouseX >= BTN_X && mouseX <= BTN_X + BTN_WIDTH && mouseY >= QUIT_Y &&
                      mouseY <= QUIT_Y + BTN_HEIGHT);

    if (hoverResume && _pauseMenuSelection != 0) {
        _pauseMenuSelection = 0;
    } else if (hoverQuit && _pauseMenuSelection != 1) {
        _pauseMenuSelection = 1;
    }

    // Selection with Enter/Space or mouse click
    bool select = _inputManager.isKeyJustPressed(Key::Enter) ||
                  _inputManager.isKeyJustPressed(Key::Space) ||
                  _inputManager.isMouseButtonJustPressed(0);

    if (select) {
        if (_pauseMenuSelection == 0 ||
            (hoverResume && _inputManager.isMouseButtonJustPressed(0))) {
            // Resume
            _showPauseMenu = false;
            _graphical.playKey();
        } else if (_pauseMenuSelection == 1 ||
                   (hoverQuit && _inputManager.isMouseButtonJustPressed(0))) {
            // Quit
            _graphical.playKey();
            const auto *lobby = _lobby.getCurrentLobby();
            if (lobby) {
                _lobby.leaveLobby(lobby->id);
            }
            _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
    }
}

void GameScene::renderPauseMenu() {
    // Semi-transparent dark overlay
    _graphical.drawRectangle(0, 0, 800, 600, 0, 0, 0, 200);

    // Title
    _graphical.drawText("PAUSED", 310, 150, 2.5f, 255, 255, 255);

    // Buttons
    constexpr int BTN_X = 300;
    constexpr int BTN_WIDTH = 200;
    constexpr int BTN_HEIGHT = 50;
    constexpr int RESUME_Y = 250;
    constexpr int QUIT_Y = 320;

    // Resume button
    bool resumeSelected = (_pauseMenuSelection == 0);
    if (resumeSelected) {
        _graphical.drawRectangle(BTN_X, RESUME_Y, BTN_WIDTH, BTN_HEIGHT, 0, 100, 0, 220);
    } else {
        _graphical.drawRectangle(BTN_X, RESUME_Y, BTN_WIDTH, BTN_HEIGHT, 50, 50, 50, 180);
    }
    _graphical.drawText("RESUME", BTN_X + 45, RESUME_Y + 10, 1.5f, resumeSelected ? 0 : 180,
                        resumeSelected ? 255 : 180, resumeSelected ? 0 : 180);

    // Quit button
    bool quitSelected = (_pauseMenuSelection == 1);
    if (quitSelected) {
        _graphical.drawRectangle(BTN_X, QUIT_Y, BTN_WIDTH, BTN_HEIGHT, 100, 0, 0, 220);
    } else {
        _graphical.drawRectangle(BTN_X, QUIT_Y, BTN_WIDTH, BTN_HEIGHT, 50, 50, 50, 180);
    }
    _graphical.drawText("QUIT", BTN_X + 65, QUIT_Y + 10, 1.5f, quitSelected ? 255 : 180,
                        quitSelected ? 100 : 180, quitSelected ? 100 : 180);

    // Instructions
    _graphical.drawText("Press ESC to resume", 290, 420, 0.8f, 150, 150, 150);
    _graphical.drawText("Use UP/DOWN + ENTER or click", 240, 450, 0.7f, 120, 120, 120);
}

} // namespace scene
} // namespace ecs