/*
** EPITECH PROJECT, 2025
** RType
** File description:
** CreateLobbyScene - Implementation
*/

#include <iostream>

#include "CreateLobbyScene.hpp"
#include "EntityFactory.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"

#include "Ecs/Components/Comp_SceneEntity.hpp"
#include "Ecs/Components/Comp_Text.hpp"
#include "Graphical/GraphicalLibrary.hpp"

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
    _inputManager.trackKey(Key::Left);
    _inputManager.trackKey(Key::Right);
    _inputManager.trackKey(Key::Up);
    _inputManager.trackKey(Key::Down);
    _inputManager.trackKey(Key::Tab);

    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
}

void CreateLobbyScene::onEnter(Registry &registry) {
    std::cout << "Entering Create Lobby Scene" << std::endl;

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::CreateLobby);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::CreateLobby);

    auto winSize = _graphical.getWindowSize();
    int winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.6f;
        return (winW - textWidth) / 2.0f;
    };

    _titleEntity = EntityFactory::createText(
        registry, "CREATE LOBBY", centerX("CREATE LOBBY", 2.0f), 100, 2.0f, SceneType::CreateLobby);

    _promptEntity =
        EntityFactory::createText(registry, "Enter lobby name:", centerX("Enter lobby name:", 1.0f),
                                  250, 1.0f, SceneType::CreateLobby);
    float inputLeftX = WINDOW_WIDTH * 0.35f;
    _inputEntity =
        EntityFactory::createText(registry, "> ", inputLeftX, 300, 1.2f, SceneType::CreateLobby);

    _modeEntity = EntityFactory::createText(registry, "Game Mode:", centerX("Game Mode:", 1.0f),
                                             350, 1.0f, SceneType::CreateLobby);
    _modeValueEntity = EntityFactory::createText(registry, "< NORMAL >", centerX("< NORMAL >", 1.2f),
                                                  390, 1.2f, SceneType::CreateLobby);

    _instructionEntity = EntityFactory::createText(registry, "TAB to change mode, ENTER to create",
                                                   centerX("TAB to change mode, ENTER to create", 0.7f), 460,
                                                   0.7f, SceneType::CreateLobby);

    _backInstructionEntity = EntityFactory::createText(registry, "Press ESC to go back",
                                                       centerX("Press ESC to go back", 0.8f), 500,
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
            _graphical, _lobby, _inputManager, _factory, _host, _lobby.getPlayerName()));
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
                // Add lowercase by default, uppercase if Shift is held
                bool shiftHeld = _graphical.isBeingPressed(Key::LShift) ||
                                 _graphical.isBeingPressed(Key::RShift);
                _textInput += shiftHeld ? c : (c + 32);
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

    // Toggle game mode with Tab key
    if (_inputManager.isKeyJustPressed(Key::Tab)) {
        _selectedMode = (_selectedMode == network::lobby::GameMode::NORMAL)
                            ? network::lobby::GameMode::ENDLESS
                            : network::lobby::GameMode::NORMAL;
        _graphical.playKey();
        std::cout << "[CreateLobby] Mode changed to: "
                  << (_selectedMode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL")
                  << std::endl;
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        if (!_textInput.empty()) {
            std::cout << "Creating lobby with name: " << _textInput
                      << " mode: " << (_selectedMode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL")
                      << std::endl;
            _lobbyName = _textInput;
            std::string playerName = _lobby.getPlayerName();
            if (playerName.empty()) {
                playerName = "Player";
            }
            _lobby.createLobby(playerName, _selectedMode, _lobbyName);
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

    if (_modeValueEntity < textComponents.size() && textComponents[_modeValueEntity].has_value()) {
        std::string modeText = (_selectedMode == network::lobby::GameMode::ENDLESS)
                                   ? "< ENDLESS >"
                                   : "< NORMAL >";
        textComponents[_modeValueEntity]->content = modeText;
    }
}

} // namespace scene
} // namespace ecs