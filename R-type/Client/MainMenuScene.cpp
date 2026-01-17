/*
** EPITECH PROJECT, 2025
** RType
** File description:
** MainMenuScene - Implementation
*/

#include "MainMenuScene.hpp"
#include "ChangeNameScene.hpp"
#include "EntityFactory.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "LobbyListScene.hpp"
#include "SettingsScene.hpp"
#include "WaitingRoomScene.hpp"

#include "Ecs/Components/Comp_Button.hpp"
#include "Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_CREATE_LOBBY = 1;
constexpr int BTN_JOIN_LOBBY = 2;
constexpr int BTN_CHANGE_NAME = 3;
constexpr int BTN_SETTINGS = 4;
} // namespace

MainMenuScene::MainMenuScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                             InputManager &inputManager, network::INetworkFactory &factory,
                             const std::string &host)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host) {
    _inputManager.trackKey(Key::Escape);
}

void MainMenuScene::onEnter(Registry &registry) {
    std::cout << "Entering Main Menu Scene" << std::endl;

    using namespace ecs::component;

    auto winSize = _graphical.getWindowSize();
    int winW = WINDOW_WIDTH;
    auto centerTextX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.6f;
        return (winW - textWidth) / 2.0f;
    };
    int buttonWidth = 300;
    float buttonCenterX = (winW - buttonWidth) / 2.0f + 50.0f;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::MainMenu);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::MainMenu);

    _titleEntity =
        EntityFactory::createText(registry, "R-TYPE LOBBY", centerTextX("R-TYPE LOBBY", 2.0f), 100,
                                  2.0f, SceneType::MainMenu);

    if (_lobby.isConnected()) {
        _createButtonEntity =
            EntityFactory::createButton(registry, "Create Lobby", buttonCenterX, 250,
                                        BTN_CREATE_LOBBY, buttonWidth, 26, SceneType::MainMenu);
        _createButtonEntity = EntityFactory::createButtonSprite(
            registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
            240, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH, SceneType::MainMenu);

        _joinButtonEntity =
            EntityFactory::createButton(registry, "Join Lobby", buttonCenterX, 320, BTN_JOIN_LOBBY,
                                        buttonWidth, 26, SceneType::MainMenu);
        _joinButtonEntity = EntityFactory::createButtonSprite(
            registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
            310, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH, SceneType::MainMenu);

        _changeNameButtonEntity =
            EntityFactory::createButton(registry, "Change Name", buttonCenterX, 390,
                                        BTN_CHANGE_NAME, buttonWidth, 26, SceneType::MainMenu);

        _changeNameButtonEntity = EntityFactory::createButtonSprite(
            registry, "R-type/Client/Assets/sprites/Menu_buttons.png", (winW - buttonWidth) / 2,
            380, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH, SceneType::MainMenu);

        _instructionEntity = EntityFactory::createText(registry, "Press ESC to quit",
                                                       centerTextX("Press ESC to quit", 0.8f), 500,
                                                       0.8f, SceneType::MainMenu);
    }

    // Settings button in top right corner (always visible)
    EntityFactory::createButton(registry, "Settings", winW - 120, 10, BTN_SETTINGS, 100, 35,
                                SceneType::MainMenu);

    if (!_lobby.isConnected()) {
        _instructionEntity = EntityFactory::createText(registry, "Connecting to server...",
                                                       centerTextX("Connecting to server...", 1.0f),
                                                       300, 1.0f, SceneType::MainMenu);
    }

    _lobby.onLobbyJoined([this](const auto &lobbyInfo) {
        std::cout << "Lobby created and joined!" << std::endl;
        _lobbyJoined = true;
    });
}

void MainMenuScene::onExit(Registry &registry) {
    std::cout << "Exiting Main Menu Scene" << std::endl;
    _lobby.onLobbyJoined(nullptr);
}

void MainMenuScene::tick_run(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        std::cout << "ESC pressed, closing window..." << std::endl;
        _graphical.closeWindow();
        return;
    }

    handleButtonClicks(registry);

    if (_lobbyJoined) {
        _lobbyJoined = false;
        std::string playerName = _lobby.getPlayerName();
        if (playerName.empty()) {
            playerName = "Player";
        }
        _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
            _graphical, _lobby, _inputManager, _factory, _host, playerName));
    }
}

void MainMenuScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        buttons[i]->wasClicked = false;

        switch (buttons[i]->buttonId) {
            case BTN_CREATE_LOBBY: {
                std::cout << "Create Lobby clicked!" << std::endl;
                std::string playerName = _lobby.getPlayerName();
                if (playerName.empty()) {
                    playerName = "Player";
                }
                _lobby.createLobby(playerName);
                return;
            }

            case BTN_JOIN_LOBBY:
                std::cout << "Join Lobby clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<LobbyListScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            case BTN_CHANGE_NAME:
                std::cout << "Change Name clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<ChangeNameScene>(
                    _graphical, _lobby, _inputManager, _factory, _host, _lobby.getPlayerName()));
                return;

            case BTN_SETTINGS:
                std::cout << "Settings clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<SettingsScene>(
                    _graphical, _lobby, _inputManager, _factory, _host, SettingsGameType::RTYPE));
                return;

            default:
                break;
        }
    }
}
} // namespace scene
} // namespace ecs