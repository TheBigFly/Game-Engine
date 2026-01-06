/*
** EPITECH PROJECT, 2025
** RType
** File description:
** MainMenuScene - Implementation
*/

#include "MainMenuScene.hpp"
#include "CreateLobbyScene.hpp"
#include "EntityFactory.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "LobbyListScene.hpp"

#include "../Ecs/Components/Comp_Button.hpp"
#include "../Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_CREATE_LOBBY = 1;
constexpr int BTN_JOIN_LOBBY = 2;
constexpr int BTN_REFRESH_LIST = 3;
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

    EntityFactory::createBackground(registry, "Client/Graphical/sprites/background.png", 0, 0, 800, 600, -50.0f,
                                    -800.0f, 1600.0f, SceneType::MainMenu);
    EntityFactory::createBackground(registry, "Client/Graphical/sprites/background.png", 800, 0, 800, 600, -50.0f,
                                    -800.0f, 1600.0f, SceneType::MainMenu);

    _titleEntity =
        EntityFactory::createText(registry, "R-TYPE LOBBY", 300, 100, 2.0f, SceneType::MainMenu);

    if (_lobby.isConnected()) {
        _createButtonEntity = EntityFactory::createButton(
            registry, "Create Lobby", 300, 250, BTN_CREATE_LOBBY, 300, 50, SceneType::MainMenu);

        _joinButtonEntity = EntityFactory::createButton(
            registry, "Join Lobby", 300, 320, BTN_JOIN_LOBBY, 300, 50, SceneType::MainMenu);

        _refreshButtonEntity = EntityFactory::createButton(
            registry, "Refresh List", 300, 390, BTN_REFRESH_LIST, 300, 50, SceneType::MainMenu);

        _instructionEntity = EntityFactory::createText(registry, "Press ESC to quit", 250, 500,
                                                       0.8f, SceneType::MainMenu);
    } else {
        _instructionEntity = EntityFactory::createText(registry, "Connecting to server...", 250,
                                                       300, 1.0f, SceneType::MainMenu);
    }
}

void MainMenuScene::onExit(Registry &registry) {
    std::cout << "Exiting Main Menu Scene" << std::endl;
}

void MainMenuScene::tick_run(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        std::cout << "ESC pressed, closing window..." << std::endl;
        _graphical.closeWindow();
        return;
    }

    handleButtonClicks(registry);
}

void MainMenuScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        buttons[i]->wasClicked = false;

        switch (buttons[i]->buttonId) {
            case BTN_CREATE_LOBBY:
                std::cout << "Create Lobby clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<CreateLobbyScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            case BTN_JOIN_LOBBY:
                std::cout << "Join Lobby clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<LobbyListScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            case BTN_REFRESH_LIST:
                std::cout << "Refresh List clicked! Going to lobby list..." << std::endl;
                _sceneManager->switchScene(std::make_unique<LobbyListScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            default:
                break;
        }
    }
}
} // namespace scene
} // namespace ecs