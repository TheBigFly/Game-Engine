/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** WaitingRoomScene - Implementation
*/

#include "WaitingRoomScene.hpp"
#include "BombermanGameScene.hpp"
#include "Ecs/Components/Comp_SceneEntity.hpp"
#include "Ecs/Components/Comp_Text.hpp"
#include "EntityFactory.hpp"
#include "MainMenuScene.hpp"

#include <iostream>
#include <sstream>

namespace bomberman {
namespace scene {

namespace Key = graphical_rtype::Key;

WaitingRoomScene::WaitingRoomScene(graphical_rtype::IGraphicalLIbrary &graphical,
                                   LobbyClient &lobby, InputManager &inputManager,
                                   network::INetworkFactory &factory, const std::string &host,
                                   const std::string &playerName)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _playerName(playerName) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey('L');
    _inputManager.trackKey(Key::Backspace);
    _inputManager.trackKey('C');
    _inputManager.trackKey(Key::Enter);
    _inputManager.trackKey(Key::Space);

    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
}

void WaitingRoomScene::onEnter(Registry &registry) {
    std::cout << "Entering Bomberman Waiting Room Scene" << std::endl;

    using namespace ecs::component;

    ecs::EntityFactory::createBackground(registry, "Bomberman/Client/Assets/sprites/background.png",
                                         0, 0, 800, 600, -50.0f, -800.0f, 1600.0f,
                                         SceneType::WaitingRoom);
    ecs::EntityFactory::createBackground(registry, "Bomberman/Client/Assets/sprites/background.png",
                                         800, 0, 800, 600, -50.0f, -800.0f, 1600.0f,
                                         SceneType::WaitingRoom);

    _titleEntity = ecs::EntityFactory::createText(registry, "BOMBERMAN - WAITING ROOM", 120, 50,
                                                  1.5f, SceneType::WaitingRoom);

    const auto *currentLobby = _lobby.getCurrentLobby();
    if (currentLobby) {
        std::ostringstream oss;
        oss << "Lobby #" << static_cast<int>(currentLobby->id);
        _lobbyIdEntity = ecs::EntityFactory::createText(registry, oss.str(), 300, 120, 1.5f,
                                                        SceneType::WaitingRoom);
    } else {
        _lobbyIdEntity = ecs::EntityFactory::createText(registry, "Lobby #?", 300, 120, 1.5f,
                                                        SceneType::WaitingRoom);
    }

    _playersLabelEntity = ecs::EntityFactory::createText(registry, "Players:", 300, 180, 1.2f,
                                                         SceneType::WaitingRoom);

    _player1Entity =
        ecs::EntityFactory::createText(registry, "1. ...", 320, 220, 1.0f, SceneType::WaitingRoom);
    _player2Entity =
        ecs::EntityFactory::createText(registry, "2. ...", 320, 250, 1.0f, SceneType::WaitingRoom);
    _player3Entity =
        ecs::EntityFactory::createText(registry, "3. ...", 320, 280, 1.0f, SceneType::WaitingRoom);
    _player4Entity =
        ecs::EntityFactory::createText(registry, "4. ...", 320, 310, 1.0f, SceneType::WaitingRoom);

    _instructionEntity = ecs::EntityFactory::createText(registry, "Waiting for other players...",
                                                        200, 350, 1.0f, SceneType::WaitingRoom);
    _backInstructionEntity =
        ecs::EntityFactory::createText(registry, "ESC: Leave | BKSP: Delete | L: Launch | C: Chat",
                                       150, 550, 0.8f, SceneType::WaitingRoom);

    _chatTextEntity =
        ecs::EntityFactory::createText(registry, "", 50, 400, 0.6f, SceneType::WaitingRoom);

    _chatInputEntity =
        ecs::EntityFactory::createText(registry, "", 50, 520, 0.8f, SceneType::WaitingRoom);

    _lobby.onGameStart([this](uint16_t udpPort, uint8_t levelId) {
        std::cout << "[BombermanWaitingRoom] Game starting on UDP port " << udpPort << "!"
                  << std::endl;
        _gamePort = udpPort;
        _shouldStartGame = true;
    });

    _lobby.onLobbyDeleted([this]() {
        std::cout << "[BombermanWaitingRoom] Lobby has been deleted." << std::endl;
        _shouldReturnToMenu = true;
    });

    _lobby.onLobbyChat([this](const std::string &name, const std::string &msg) {
        std::stringstream ss;
        ss << "[" << name << "]: " << msg;
        _chatHistory.push_back(ss.str());
        if (_chatHistory.size() > 6) {
            _chatHistory.erase(_chatHistory.begin());
        }
    });
}

void WaitingRoomScene::onExit(Registry &registry) {
    std::cout << "Exiting Bomberman Waiting Room Scene" << std::endl;
    _lobby.onGameStart(nullptr);
    _lobby.onLobbyDeleted(nullptr);
    _lobby.onLobbyChat(nullptr);
}

void WaitingRoomScene::tick_run(Registry &registry) {
    _frameCount++;

    if (_shouldReturnToMenu) {
        std::cout << "[BombermanWaitingRoom] Returning to Main Menu (Lobby deleted)" << std::endl;
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    updatePlayerList(registry);
    updateChatDisplay(registry);
    updateInputDisplay(registry);

    if (_shouldStartGame && _gamePort != 0) {
        std::cout << "[BombermanWaitingRoom] Switching to BombermanGameScene on port " << _gamePort
                  << "..." << std::endl;
        _sceneManager->switchScene(std::make_unique<BombermanGameScene>(
            _graphical, _lobby, _inputManager, _factory, _host, _gamePort, _playerName));
        return;
    }

    if (_isTyping) {
        handleChatInput(registry);
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        const auto *currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            _lobby.leaveLobby(currentLobby->id);
        }
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Backspace)) {
        const auto *currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            std::cout << "[BombermanWaitingRoom] Requesting to delete lobby "
                      << (int)currentLobby->id << std::endl;
            _lobby.deleteLobby(currentLobby->id);
        }
    }

    if (_inputManager.isKeyJustPressed('L')) {
        const auto *currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            int playerCount = 0;
            for (int i = 0; i < 4; i++) {
                if (currentLobby->playerNames[i][0] != '\0') {
                    playerCount++;
                }
            }
            if (playerCount >= 2) {
                std::cout << "[BombermanWaitingRoom] Launching game..." << std::endl;
                _lobby.launchGame(currentLobby->id);
            } else {
                std::cout << "[BombermanWaitingRoom] Need at least 2 players to start" << std::endl;
            }
        }
    }

    if (_inputManager.isKeyJustPressed('C')) {
        _isTyping = true;
        _chatInput.clear();
        std::cout << "[BombermanWaitingRoom] Chat mode enabled" << std::endl;
    }
}

void WaitingRoomScene::handleChatInput(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        _isTyping = false;
        _chatInput.clear();
        std::cout << "[BombermanWaitingRoom] Chat cancelled" << std::endl;
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        if (!_chatInput.empty()) {
            _lobby.sendChat(_chatInput);
            _chatInput.clear();
        }
        _isTyping = false;
        std::cout << "[BombermanWaitingRoom] Message sent, exiting chat mode" << std::endl;
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Backspace)) {
        if (!_chatInput.empty()) {
            _chatInput.pop_back();
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Space)) {
        if (_chatInput.length() < 255) {
            _chatInput += ' ';
        }
    }

    for (char c = 'A'; c <= 'Z'; ++c) {
        if (_inputManager.isKeyJustPressed(c)) {
            if (_chatInput.length() < 255) {
                bool shiftHeld = _graphical.isBeingPressed(Key::LShift) ||
                                 _graphical.isBeingPressed(Key::RShift);
                _chatInput += shiftHeld ? c : (c + 32);
            }
        }
    }
}

void WaitingRoomScene::updateInputDisplay(Registry &registry) {
    auto &textComponents = registry.get_components<ecs::component::Text>();
    if (_chatInputEntity < textComponents.size() && textComponents[_chatInputEntity].has_value()) {
        if (_isTyping) {
            std::string display = "> " + _chatInput;
            if ((_frameCount / 30) % 2 == 0) {
                display += "_";
            }
            textComponents[_chatInputEntity]->content = display;
        } else {
            textComponents[_chatInputEntity]->content = "";
        }
    }
}

void WaitingRoomScene::updatePlayerList(Registry &registry) {
    const auto *currentLobby = _lobby.getCurrentLobby();
    if (!currentLobby)
        return;

    auto &textComponents = registry.get_components<ecs::component::Text>();

    size_t playerEntities[] = {_player1Entity, _player2Entity, _player3Entity, _player4Entity};
    for (int i = 0; i < 4; i++) {
        if (playerEntities[i] < textComponents.size() &&
            textComponents[playerEntities[i]].has_value()) {
            const char *name = currentLobby->playerNames[i];
            std::string displayName = (name[0] != '\0') ? name : "...";
            std::ostringstream oss;
            oss << (i + 1) << ". " << displayName;
            textComponents[playerEntities[i]]->content = oss.str();
        }
    }

    if (_instructionEntity < textComponents.size() &&
        textComponents[_instructionEntity].has_value()) {
        int playerCount = 0;
        for (int i = 0; i < 4; i++) {
            if (currentLobby->playerNames[i][0] != '\0') {
                playerCount++;
            }
        }
        if (playerCount < 2) {
            textComponents[_instructionEntity]->content = "Waiting for other players... (min 2)";
        } else {
            textComponents[_instructionEntity]->content = "Press L to launch game";
        }
    }
}

void WaitingRoomScene::updateChatDisplay(Registry &registry) {
    auto &textComponents = registry.get_components<ecs::component::Text>();
    if (_chatTextEntity < textComponents.size() && textComponents[_chatTextEntity].has_value()) {
        std::stringstream ss;
        for (const auto &msg : _chatHistory) {
            ss << msg << "\n";
        }
        textComponents[_chatTextEntity]->content = ss.str();
    }
}

} // namespace scene
} // namespace bomberman
