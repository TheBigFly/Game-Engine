/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** GameResultScene - Implementation
*/

#include "GameResultScene.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"
#include "../../Client/EntityFactory.hpp"

#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>

namespace bomberman {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_BACK_TO_MENU = 1;
constexpr int BTN_PLAY_AGAIN = 2;
} // namespace

GameResultScene::GameResultScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                                 InputManager &inputManager, network::INetworkFactory &factory,
                                 const std::string &host, GameResultType resultType,
                                 uint8_t winnerId)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _resultType(resultType), _winnerId(winnerId) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey(Key::Enter);
}

void GameResultScene::onEnter(Registry &registry) {
    std::cout << "Entering Bomberman Game Result Scene" << std::endl;

    using namespace ecs::component;

    // Background
    ecs::EntityFactory::createBackground(registry, "Bomberman/Client/Assets/sprites/background.png",
                                         0, 0, 800, 600, -50.0f, -800.0f, 1600.0f,
                                         SceneType::GameResult);
    ecs::EntityFactory::createBackground(registry, "Bomberman/Client/Assets/sprites/background.png",
                                         800, 0, 800, 600, -50.0f, -800.0f, 1600.0f,
                                         SceneType::GameResult);

    std::string title;
    std::string message;

    switch (_resultType) {
        case GameResultType::Victory:
            title = "VICTORY!";
            message = "Player " + std::to_string(_winnerId + 1) + " wins!";
            break;
        case GameResultType::Defeat:
            title = "GAME OVER";
            message = "You have been eliminated!";
            break;
        case GameResultType::Draw:
            title = "DRAW!";
            message = "No winner this time!";
            break;
        case GameResultType::Disconnected:
            title = "DISCONNECTED";
            message = "Connection to server lost.";
            break;
    }

    // Title
    _titleEntity = ecs::EntityFactory::createText(registry, title, 250, 150, 2.5f,
                                                  SceneType::GameResult);

    // Message
    _messageEntity = ecs::EntityFactory::createText(registry, message, 200, 280, 1.2f,
                                                    SceneType::GameResult);

    // Buttons
    float buttonCenterX = 250.0f;
    int buttonWidth = 300;

    _playAgainButtonEntity =
        ecs::EntityFactory::createButton(registry, "Play Again", buttonCenterX, 380,
                                         BTN_PLAY_AGAIN, buttonWidth, 50, SceneType::GameResult);

    _backButtonEntity =
        ecs::EntityFactory::createButton(registry, "Back to Menu", buttonCenterX, 450,
                                         BTN_BACK_TO_MENU, buttonWidth, 50, SceneType::GameResult);
}

void GameResultScene::onExit(Registry &registry) {
    std::cout << "Exiting Bomberman Game Result Scene" << std::endl;
}

void GameResultScene::tick_run(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _lobby.leaveLobby(lobby->id);
        }
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        // Return to waiting room to play again
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
                _graphical, _lobby, _inputManager, _factory, _host, _lobby.getPlayerName()));
        } else {
            _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
        return;
    }

    handleButtonClicks(registry);
}

void GameResultScene::render(Registry &registry) {
    // Rendering is handled by the DrawSprite system
}

void GameResultScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<ecs::component::Button>();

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

            case BTN_PLAY_AGAIN: {
                std::cout << "Play Again clicked!" << std::endl;
                const auto *lobby = _lobby.getCurrentLobby();
                if (lobby) {
                    _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
                        _graphical, _lobby, _inputManager, _factory, _host, _lobby.getPlayerName()));
                } else {
                    _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                        _graphical, _lobby, _inputManager, _factory, _host));
                }
                return;
            }

            default:
                break;
        }
    }
}

} // namespace scene
} // namespace bomberman
