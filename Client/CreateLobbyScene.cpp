#include "CreateLobbyScene.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Text.hpp"
#include "../Components/Comp_Button.hpp"
#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace {
    constexpr int ESCAPE = 36;
    constexpr int ENTER = 58;
    constexpr int SPACE = 57;
    constexpr int BACKSPACE = 59;
    constexpr int A = 0;
    constexpr int Z = 25;
}

CreateLobbyScene::CreateLobbyScene(graphical_rtype::GraphicalLibrary& _graphical,
                                   LobbyClient& lobby,
                                   network::INetworkFactory& factory,
                                   const std::string& host)
    : _graphical(_graphical), _lobby(lobby), _factory(factory), _host(host)
{
    _registry = std::make_unique<Registry>();
    _registry->register_component<ecs::component::Position>();
    _registry->register_component<ecs::component::Text>();
    _registry->register_component<ecs::component::Button>();

    _drawTextSystem = std::make_unique<ecs::system::DrawText>(_graphical);
}

void CreateLobbyScene::onEnter() {
    std::cout << "Entering Create Lobby Scene" << std::endl;

    if (!_entitiesCreated) {
        _titleEntity = createTextEntity("CREATE LOBBY", 300, 100, 2.0f);
        _promptEntity = createTextEntity("Enter your name:", 250, 250, 1.0f);
        _instructionEntity = createTextEntity("Press ENTER to create", 220, 400, 0.8f);
        _backInstructionEntity = createTextEntity("Press ESC to go back", 220, 450, 0.8f);

        _inputEntity = createTextEntity("> ", 250, 300, 1.2f);

        _entitiesCreated = true;
    }

    _lobby.onLobbyJoined([this](const auto& lobbyInfo) {
        std::cout << "Lobby created! Switching to waiting room..." << std::endl;
        _lobbyjoin = true;
        //_sceneManager->switchScene(std::make_unique<WaitingRoomScene>(_graphical, _lobby, _factory, _host, _playerName));
    });
}

void CreateLobbyScene::onExit() {
    std::cout << "Exiting Create Lobby Scene" << std::endl;
}

void CreateLobbyScene::update(float deltaTime) {
    _lobby.update();
    handleTextInput();
}

void CreateLobbyScene::render() {
    _graphical.clearWindow();
    _drawTextSystem->tick_run(*_registry);
    _graphical.display_game_window();
}

void CreateLobbyScene::handleTextInput() {
    if (wasKeyJustPressed(ESCAPE)) {
        _sceneManager->switchScene(std::make_unique<MainMenuScene>(_graphical, _lobby, _factory, _host));
        return;
    }

    bool inputChanged = false;

    for (int key = A; key <= Z; key++) {
        if (wasKeyJustPressed(key)) {
            if (_textInput.length() < 31) {
                _textInput += static_cast<char>('A' + (key - A));
                inputChanged = true;
            }
        }
    }

    if (wasKeyJustPressed(SPACE)) {
        if (_textInput.length() < 31) {
            _textInput += ' ';
            inputChanged = true;
        }
    }

    if (wasKeyJustPressed(BACKSPACE)) {
        if (!_textInput.empty()) {
            _textInput.pop_back();
            inputChanged = true;
        }
    }

    if (wasKeyJustPressed(ENTER)) {
        if (!_textInput.empty()) {
            std::cout << "Creating lobby with name: " << _textInput << std::endl;
            _lobby.createLobby(_textInput);
            _playerName = _textInput;
        }
    }

    if (inputChanged || _isTyping) {
        auto& textComponents = _registry->get_components<ecs::component::Text>();
        if (_inputEntity < textComponents.size() && textComponents[_inputEntity]) {
            std::string displayText = "> " + _textInput;
            if (_isTyping && (static_cast<int>(_textInput.length()) % 2 == 0)) {
                displayText += "_";
            }
            textComponents[_inputEntity]->content = displayText;
        }
    }
    if (_lobbyjoin) {
        _lobbyjoin = false;
        _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(_graphical, _lobby, _factory, _host, _playerName));
    }
}

bool CreateLobbyScene::wasKeyJustPressed(int key) {
    bool currentState = _graphical.isBeingPressed(key);
    bool previousState = _previousKeyState[key];
    _previousKeyState[key] = currentState;
    return currentState && !previousState;
}

size_t CreateLobbyScene::createTextEntity(const std::string& text, float x, float y, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, scale));
    return entity;
}

}
}