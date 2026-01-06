/*
** EPITECH PROJECT, 2025
** RType
** File description:
** CreateLobbyScene - Implementation
*/

#include "CreateLobbyScene.hpp"
#include "EntityFactory.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"

#include "../Ecs/Components/Comp_SceneEntity.hpp"
#include "../Ecs/Components/Comp_Text.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

CreateLobbyScene::CreateLobbyScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                                   InputManager &inputManager, network::INetworkFactory &factory,
                                   const std::string &host)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey(Key::Enter);
    _inputManager.trackKey(Key::Space);
    _inputManager.trackKey(Key::Backspace);

    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
}

void CreateLobbyScene::onEnter(Registry &registry) {
    std::cout << "Entering Create Lobby Scene" << std::endl;

    using namespace ecs::component;

    _titleEntity =
        EntityFactory::createText(registry, "CREATE LOBBY", 300, 100, 2.0f, SceneType::CreateLobby);

    _promptEntity = EntityFactory::createText(registry, "Enter your name:", 250, 250, 1.0f,
                                              SceneType::CreateLobby);

    _inputEntity =
        EntityFactory::createText(registry, "> ", 250, 300, 1.2f, SceneType::CreateLobby);

    _instructionEntity = EntityFactory::createText(registry, "Press ENTER to create", 220, 400,
                                                   0.8f, SceneType::CreateLobby);

    _backInstructionEntity = EntityFactory::createText(registry, "Press ESC to go back", 220, 450,
                                                       0.8f, SceneType::CreateLobby);

    _lobby.onLobbyJoined([this](const auto &lobbyInfo) {
        std::cout << "Lobby created! Switching to waiting room..." << std::endl;
        _lobbyJoined = true;
    });
}

void CreateLobbyScene::onExit(Registry &registry) {
    std::cout << "Exiting Create Lobby Scene" << std::endl;
    _lobby.onLobbyJoined(nullptr);
}

void CreateLobbyScene::tick_run(Registry &registry) {
    _frameCount++;

    handleTextInput(registry);
    updateInputDisplay(registry);

    if (_lobbyJoined) {
        _lobbyJoined = false;
        _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
            _graphical, _lobby, _inputManager, _factory, _host, _playerName));
    }
}

void CreateLobbyScene::handleTextInput(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    for (char c = 'A'; c <= 'Z'; ++c) {
        if (_inputManager.isKeyJustPressed(c)) {
            if (_textInput.length() < 31) {
                _textInput += c;
            }
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Space)) {
        if (_textInput.length() < 31) {
            _textInput += ' ';
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Backspace)) {
        if (!_textInput.empty()) {
            _textInput.pop_back();
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        if (!_textInput.empty()) {
            std::cout << "Creating lobby with name: " << _textInput << std::endl;
            _playerName = _textInput;
            _lobby.createLobby(_textInput);
        }
    }
}

void CreateLobbyScene::updateInputDisplay(Registry &registry) {
    auto &textComponents = registry.get_components<component::Text>();

    if (_inputEntity < textComponents.size() && textComponents[_inputEntity].has_value()) {
        std::string displayText = "> " + _textInput;

        if ((_frameCount / 30) % 2 == 0) {
            displayText += "_";
        }

        textComponents[_inputEntity]->content = displayText;
    }
}

} // namespace scene
} // namespace ecs