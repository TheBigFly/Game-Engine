#include "WaitingRoomScene.hpp"
#include "MainMenuScene.hpp"
#include "GameScene.hpp"
#include "../Network/Asio/AsioNetworkFactory.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Text.hpp"
#include "../Components/Comp_Button.hpp"
#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace {
    constexpr int ESCAPE = 36;
    constexpr int L = 11;
}

WaitingRoomScene::WaitingRoomScene(graphical_rtype::GraphicalLibrary& _graphical,
                                   LobbyClient& lobby,
                                   network::INetworkFactory& factory,
                                   const std::string& host,
                                   const std::string& playerName)
    : _graphical(_graphical), _lobby(lobby), _factory(factory), _host(host), _playerName(playerName)
{
    _registry = std::make_unique<Registry>();
    _registry->register_component<ecs::component::Position>();
    _registry->register_component<ecs::component::Text>();
    _registry->register_component<ecs::component::Button>();

    _drawTextSystem = std::make_unique<ecs::system::DrawText>(_graphical);
}

void WaitingRoomScene::onEnter() {
    std::cout << "Entering Waiting Room Scene" << std::endl;

    if (!_entitiesCreated) {
        _titleEntity = createTextEntity("WAITING ROOM", 280, 100, 2.0f);

        const auto* currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            std::ostringstream oss;
            oss << "Lobby #" << (int)currentLobby->id;
            _lobbyIdEntity = createTextEntity(oss.str(), 300, 180, 1.5f);
        } else {
            _lobbyIdEntity = createTextEntity("Lobby #?", 300, 180, 1.5f);
        }

        _playersLabelEntity = createTextEntity("Players:", 300, 250, 1.2f);

        _player1Entity = createTextEntity("1. ...", 320, 300, 1.0f);
        _player2Entity = createTextEntity("2. ...", 320, 340, 1.0f);
        _player3Entity = createTextEntity("3. ...", 320, 380, 1.0f);
        _player4Entity = createTextEntity("4. ...", 320, 420, 1.0f);

        _instructionEntity = createTextEntity("Waiting for other players...", 200, 500, 1.0f);
        _backInstructionEntity = createTextEntity("Press ESC to leave lobby", 220, 550, 0.8f);

        _entitiesCreated = true;
    }

    _lobby.onGameStart([this](uint16_t udpPort) {
        std::cout << "[WaitingRoomScene] Game starting on UDP port " << udpPort << "!" << std::endl;
        _gamePort = udpPort;
        _shouldStartGame = true;
    });
}

void WaitingRoomScene::onExit() {
    std::cout << "Exiting Waiting Room Scene" << std::endl;
}

void WaitingRoomScene::update(float deltaTime) {
    _lobby.update();
    updatePlayerList();

    if (_shouldStartGame && _gamePort != 0) {
        std::cout << "[WaitingRoom] Switching to GameScene..." << std::endl;
        _sceneManager->switchScene(std::make_unique<ecs::scene::GameScene>(
            _graphical,
            _factory,
            _host,
            _gamePort,
            _playerName
        ));
        return;
    }

    if (wasKeyJustPressed(ESCAPE)) {
        const auto* currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            _lobby.leaveLobby(currentLobby->id);
        }
        _sceneManager->switchScene(std::make_unique<MainMenuScene>(_graphical, _lobby, _factory, _host));
        return;
    }

    if (wasKeyJustPressed(L)) {
        const auto* currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            int playerCount = 0;
            for (int i = 0; i < 4; i++) {
                if (currentLobby->playerNames[i][0] != '\0') {
                    playerCount++;
                }
            }
            if (playerCount > 1) {
                std::cout << "Launching game..." << std::endl;
                _lobby.launchGame(currentLobby->id);
            }
        }
    }
}

void WaitingRoomScene::render() {
    if (!_graphical.isOpen()) {
        return;
    }

    _graphical.clearWindow();
    _drawTextSystem->tick_run(*_registry);
    _graphical.display_game_window();
}

void WaitingRoomScene::updatePlayerList() {
    const auto* currentLobby = _lobby.getCurrentLobby();
    if (!currentLobby) return;

    auto& textComponents = _registry->get_components<ecs::component::Text>();

    size_t playerEntities[] = {_player1Entity, _player2Entity, _player3Entity, _player4Entity};
    for (int i = 0; i < 4; i++) {
        if (playerEntities[i] < textComponents.size() && textComponents[playerEntities[i]]) {
            const char* name = currentLobby->playerNames[i];
            std::string displayName = (name[0] != '\0') ? name : "...";
            std::ostringstream oss;
            oss << (i + 1) << ". " << displayName;
            textComponents[playerEntities[i]]->content = oss.str();
        }
    }

    if (_instructionEntity < textComponents.size() && textComponents[_instructionEntity]) {
        int playerCount = 0;
        for (int i = 0; i < 4; i++) {
            if (currentLobby->playerNames[i][0] != '\0') {
                playerCount++;
            }
        }
        if (playerCount == 1) {
            textComponents[_instructionEntity]->content = "Waiting for other players...";
        } else {
            textComponents[_instructionEntity]->content = "Press L to launch game";
        }
    }
}

bool WaitingRoomScene::wasKeyJustPressed(int key) {
    bool currentState = _graphical.isBeingPressed(key);
    bool previousState = _previousKeyState[key];
    _previousKeyState[key] = currentState;
    return currentState && !previousState;
}

size_t WaitingRoomScene::createTextEntity(const std::string& text, float x, float y, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, scale));
    return entity;
}

}
}