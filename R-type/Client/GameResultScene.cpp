/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameResultScene - Implementation
*/

#include "GameResultScene.hpp"
#include "EntityFactory.hpp"
#include "GameScene.hpp"
#include "MainMenuScene.hpp"

#include "Ecs/Components/Comp_Button.hpp"
#include "Ecs/Components/Comp_SceneEntity.hpp"
#include "Ecs/Components/Comp_Text.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_BACK_TO_MENU = 1;
constexpr int BTN_NEXT_LEVEL = 2;
constexpr int BTN_BACK_TO_LOBBY = 3;
constexpr uint8_t MAX_LEVEL = 5;
} // namespace

GameResultScene::GameResultScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                                 InputManager &inputManager, network::INetworkFactory &factory,
                                 const std::string &host, GameResultType resultType,
                                 int32_t finalScore, uint8_t currentLevel, uint8_t playerCount,
                                 uint32_t score1, uint32_t score2, uint32_t score3, uint32_t score4,
                                 bool isEndlessMode, uint32_t waveReached, float survivalTime)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _resultType(resultType), _finalScore(finalScore), _currentLevel(currentLevel),
      _playerCount(playerCount), _isEndlessMode(isEndlessMode), _waveReached(waveReached),
      _survivalTime(survivalTime) {
    _playerScores[0] = score1;
    _playerScores[1] = score2;
    _playerScores[2] = score3;
    _playerScores[3] = score4;
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey(Key::Enter);
}

void GameResultScene::onEnter(Registry &registry) {
    std::cout << "Entering Game Result Scene" << std::endl;

    _lobby.onGameStart([this](uint16_t udpPort, uint8_t levelId) {
        std::cout << "[GameResult] Game starting on port " << udpPort << " level " << (int)levelId
                  << std::endl;
        _nextGamePort = udpPort;
        _nextLevelId = levelId;
        _shouldStartNextGame = true;
    });

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::GameResult);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::GameResult);

    auto winSize = _graphical.getWindowSize();
    int winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.6f;
        return (winW - textWidth) / 2.0f;
    };
    int buttonWidth = 300;
    float buttonCenterX = (WINDOW_WIDTH - buttonWidth) / 2.0f + 70.0f;

    std::string title;
    std::string message;

    // Special handling for endless mode game over
    if (_isEndlessMode) {
        title = "GAME OVER";
        int minutes = static_cast<int>(_survivalTime) / 60;
        int seconds = static_cast<int>(_survivalTime) % 60;
        message = "Endless Mode - Wave " + std::to_string(_waveReached);
    } else {
        switch (_resultType) {
            case GameResultType::Victory:
                title = "VICTORY!";
                if (_currentLevel < MAX_LEVEL) {
                    message = "Level " + std::to_string(_currentLevel) + " completed!";
                } else {
                    message = "Congratulations! You beat the game!";
                }
                break;
            case GameResultType::Defeat:
                title = "DEFEAT";
                message = "Game Over. Better luck next time!";
                break;
            case GameResultType::Disconnected:
                title = "DISCONNECTED";
                message = "Connection to server lost.";
                break;
        }
    }

    bool showRanking = _isEndlessMode || (_resultType == GameResultType::Victory &&
                                          _currentLevel >= MAX_LEVEL && _playerCount > 1);

    if (showRanking) {
        _titleEntity = EntityFactory::createText(registry, title, centerX(title, 2.0f), 30, 2.0f,
                                                 SceneType::GameResult);

        EntityFactory::createText(registry, message, centerX(message, 0.8f) + 30.0f, 75, 0.8f,
                                  SceneType::GameResult);

        // For endless mode, show survival time below the message
        int statsY = 100;
        if (_isEndlessMode) {
            int minutes = static_cast<int>(_survivalTime) / 60;
            int seconds = static_cast<int>(_survivalTime) % 60;
            std::string survivalStr =
                "Survival Time: " + std::to_string(minutes) + "m " + std::to_string(seconds) + "s";
            EntityFactory::createText(registry, survivalStr, centerX(survivalStr, 1.0f) + 20.0f,
                                      statsY, 1.0f, SceneType::GameResult);
            statsY += 30;
        }

        struct PlayerRank {
            int index;
            uint32_t score;
        };
        PlayerRank ranks[4];
        for (int i = 0; i < 4; ++i) {
            ranks[i].index = i;
            ranks[i].score = (i < _playerCount) ? _playerScores[i] : 0;
        }
        for (int i = 0; i < _playerCount - 1; ++i) {
            for (int j = 0; j < _playerCount - i - 1; ++j) {
                if (ranks[j].score < ranks[j + 1].score) {
                    PlayerRank temp = ranks[j];
                    ranks[j] = ranks[j + 1];
                    ranks[j + 1] = temp;
                }
            }
        }
        std::string rankHeader = "FINAL RANKING";
        EntityFactory::createText(registry, rankHeader, centerX(rankHeader, 1.5f), statsY + 20,
                                  1.5f, SceneType::GameResult);
        std::string separator = "------------------------";
        EntityFactory::createText(registry, separator, centerX(separator, 0.8f), statsY + 55, 0.8f,
                                  SceneType::GameResult);
        int yOffset = statsY + 85;
        int rankSpacing = 45;

        for (int i = 0; i < _playerCount; ++i) {
            std::string rankLabel;
            float rankScale = 1.2f;
            if (i == 0) {
                rankLabel = "1st PLACE";
                rankScale = 1.3f;
            } else if (i == 1) {
                rankLabel = "2nd PLACE";
            } else if (i == 2) {
                rankLabel = "3rd PLACE";
            } else {
                rankLabel = "4th PLACE";
            }

            std::string playerInfo = "Player " + std::to_string(ranks[i].index + 1);
            std::string scoreInfo = std::to_string(ranks[i].score) + " pts";

            EntityFactory::createText(registry, rankLabel, centerX(rankLabel, rankScale) - 100,
                                      yOffset, rankScale, SceneType::GameResult);

            EntityFactory::createText(registry, playerInfo, centerX(playerInfo, 1.0f) + 100,
                                      yOffset, 1.0f, SceneType::GameResult);

            EntityFactory::createText(registry, scoreInfo, centerX(scoreInfo, 1.0f) + 280, yOffset,
                                      1.0f, SceneType::GameResult);

            yOffset += rankSpacing;
        }

        EntityFactory::createText(registry, separator, centerX(separator, 0.8f), yOffset + 10, 0.8f,
                                  SceneType::GameResult);

        std::string totalLabel = "TEAM TOTAL";
        std::string totalValue = std::to_string(_finalScore) + " pts";
        EntityFactory::createText(registry, totalLabel, centerX(totalLabel, 1.2f) - 80,
                                  yOffset + 45, 1.2f, SceneType::GameResult);
        EntityFactory::createText(registry, totalValue, centerX(totalValue, 1.2f) + 150,
                                  yOffset + 45, 1.2f, SceneType::GameResult);
        int btnY = yOffset + 100;
        _lobbyButtonEntity =
            EntityFactory::createButton(registry, "Back to Lobby", buttonCenterX, btnY,
                                        BTN_BACK_TO_LOBBY, buttonWidth, 50, SceneType::GameResult);
        EntityFactory::createButtonSprite(registry, "R-type/Client/Assets/sprites/Menu_buttons.png",
                                          (winW - buttonWidth) / 2, btnY - 10, 61, 26, 61, 26, 448,
                                          269, 5, buttonWidth / WINDOW_WIDTH,
                                          SceneType::GameResult);

        _backButtonEntity =
            EntityFactory::createButton(registry, "Back to Menu", buttonCenterX, btnY + 70,
                                        BTN_BACK_TO_MENU, buttonWidth, 50, SceneType::GameResult);
        EntityFactory::createButtonSprite(registry, "R-type/Client/Assets/sprites/Menu_buttons.png",
                                          (winW - buttonWidth) / 2, btnY + 60, 61, 26, 61, 26, 448,
                                          269, 5, buttonWidth / WINDOW_WIDTH,
                                          SceneType::GameResult);

    } else {
        _titleEntity = EntityFactory::createText(registry, title, centerX(title, 2.5f), 120, 2.5f,
                                                 SceneType::GameResult);

        std::string scoreText = "Final Score: " + std::to_string(_finalScore);
        _scoreEntity =
            EntityFactory::createText(registry, scoreText, centerX(scoreText, 1.5f) + 40.0f, 220,
                                      1.5f, SceneType::GameResult);

        _messageEntity = EntityFactory::createText(
            registry, message, centerX(message, 1.0f) + 60.0f, 290, 1.0f, SceneType::GameResult);

        if (_resultType == GameResultType::Victory && _currentLevel < MAX_LEVEL) {
            std::string nextLevelText = "Next Level (" + std::to_string(_currentLevel + 1) + ")";
            _nextLevelButtonEntity =
                EntityFactory::createButton(registry, nextLevelText, buttonCenterX, 340,
                                            BTN_NEXT_LEVEL, buttonWidth, 50, SceneType::GameResult);
            EntityFactory::createButtonSprite(
                registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
                330, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
                SceneType::GameResult);

            _lobbyButtonEntity = EntityFactory::createButton(
                registry, "Back to Lobby", buttonCenterX, 410, BTN_BACK_TO_LOBBY, buttonWidth, 50,
                SceneType::GameResult);
            EntityFactory::createButtonSprite(
                registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
                400, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
                SceneType::GameResult);

            _backButtonEntity = EntityFactory::createButton(registry, "Back to Menu", buttonCenterX,
                                                            480, BTN_BACK_TO_MENU, buttonWidth, 50,
                                                            SceneType::GameResult);
            EntityFactory::createButtonSprite(
                registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
                470, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
                SceneType::GameResult);

        } else {
            _lobbyButtonEntity = EntityFactory::createButton(
                registry, "Back to Lobby", buttonCenterX, 380, BTN_BACK_TO_LOBBY, buttonWidth, 50,
                SceneType::GameResult);
            EntityFactory::createButtonSprite(
                registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
                370, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
                SceneType::GameResult);

            _backButtonEntity = EntityFactory::createButton(registry, "Back to Menu", buttonCenterX,
                                                            450, BTN_BACK_TO_MENU, buttonWidth, 50,
                                                            SceneType::GameResult);
            EntityFactory::createButtonSprite(
                registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
                440, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
                SceneType::GameResult);
        }
    }

    _loadingTextEntity =
        EntityFactory::createText(registry, "", 280, 500, 1.2f, SceneType::GameResult);
}

void GameResultScene::onExit(Registry &registry) {
    std::cout << "Exiting Game Result Scene" << std::endl;
    _lobby.onGameStart(nullptr);
}

void GameResultScene::tick_run(Registry &registry) {
    _lobby.update();

    if (_shouldStartNextGame && _nextGamePort != 0) {
        std::cout << "[GameResult] Switching to GameScene level " << (int)_nextLevelId << std::endl;
        _sceneManager->switchScene(std::make_unique<GameScene>(
            _graphical, _lobby, _inputManager, _factory, _host, _nextGamePort,
            _lobby.getPlayerName(), _nextLevelId, _finalScore));
        return;
    }

    if (_waitingForNextLevel) {
        auto &textComponents = registry.get_components<component::Text>();
        if (_loadingTextEntity < textComponents.size() &&
            textComponents[_loadingTextEntity].has_value()) {
            textComponents[_loadingTextEntity]->content = "Starting next level...";
        }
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

    if (_inputManager.isKeyJustPressed(Key::Enter) && !_waitingForNextLevel) {
        if (_resultType == GameResultType::Victory && _currentLevel < MAX_LEVEL) {
            startNextLevel();
        } else {
            const auto *lobby = _lobby.getCurrentLobby();
            if (lobby) {
                _lobby.leaveLobby(lobby->id);
            }
            _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
        return;
    }

    handleButtonClicks(registry);
}

void GameResultScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        buttons[i]->wasClicked = false;

        switch (buttons[i]->buttonId) {
            case BTN_BACK_TO_MENU: {
                std::cout << "Back to Menu clicked!" << std::endl;
                const auto *lobby = _lobby.getCurrentLobby();
                if (lobby) {
                    _lobby.leaveLobby(lobby->id);
                }
                _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;
            }

            case BTN_BACK_TO_LOBBY: {
                std::cout << "Back to Lobby clicked!" << std::endl;
                const auto *lobby = _lobby.getCurrentLobby();
                if (lobby) {
                    std::cout << "[GameResult] Current lobby ID: " << (int)lobby->id << std::endl;
                } else {
                    std::cout << "[GameResult] No current lobby, going to main menu instead"
                              << std::endl;
                    _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                        _graphical, _lobby, _inputManager, _factory, _host));
                    return;
                }
                _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
                    _graphical, _lobby, _inputManager, _factory, _host, _lobby.getPlayerName()));
                return;
            }

            case BTN_NEXT_LEVEL:
                if (!_waitingForNextLevel) {
                    std::cout << "Next Level clicked!" << std::endl;
                    startNextLevel();
                }
                return;

            default:
                break;
        }
    }
}

void GameResultScene::startNextLevel() {
    uint8_t nextLevel = _currentLevel + 1;
    if (nextLevel > MAX_LEVEL) {
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _lobby.leaveLobby(lobby->id);
        }
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    const auto *lobby = _lobby.getCurrentLobby();
    if (lobby) {
        _waitingForNextLevel = true;
        std::cout << "[GameResult] Starting level " << (int)nextLevel << ", please wait..."
                  << std::endl;
        auto payload = network::lobby::ProtocolBuilder::launchGame(lobby->id, nextLevel);
        _lobby.send(payload.data);
    } else {
        std::cout << "[GameResult] No lobby found, returning to menu" << std::endl;
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
    }
}
} // namespace scene
} // namespace ecs