#include "WaitingRoomScene.hpp"
#include "EntityFactory.hpp"
#include "GameScene.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "MainMenuScene.hpp"

#include "../Ecs/Components/Comp_SceneEntity.hpp"
#include "../Ecs/Components/Comp_Text.hpp"

#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

WaitingRoomScene::WaitingRoomScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                                   InputManager &inputManager, network::INetworkFactory &factory,
                                   const std::string &host, const std::string &playerName)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _playerName(playerName) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey('L');
    _inputManager.trackKey(Key::Backspace);
    // [NEW] Track C for chat testing
    _inputManager.trackKey('C');
}

void WaitingRoomScene::onEnter(Registry &registry) {
    std::cout << "Entering Waiting Room Scene" << std::endl;

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "Client/Graphical/sprites/background.png", 0, 0, 800,
                                    600, -50.0f, -800.0f, 1600.0f, SceneType::WaitingRoom);
    EntityFactory::createBackground(registry, "Client/Graphical/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::WaitingRoom);

    _titleEntity =
        EntityFactory::createText(registry, "WAITING ROOM", 200, 100, 2.0f, SceneType::WaitingRoom);

    const auto *currentLobby = _lobby.getCurrentLobby();
    if (currentLobby) {
        std::ostringstream oss;
        oss << "Lobby #" << static_cast<int>(currentLobby->id);
        _lobbyIdEntity =
            EntityFactory::createText(registry, oss.str(), 300, 180, 1.5f, SceneType::WaitingRoom);
    } else {
        _lobbyIdEntity =
            EntityFactory::createText(registry, "Lobby #?", 300, 180, 1.5f, SceneType::WaitingRoom);
    }

    _playersLabelEntity =
        EntityFactory::createText(registry, "Players:", 300, 250, 1.2f, SceneType::WaitingRoom);

    _player1Entity =
        EntityFactory::createText(registry, "1. ...", 320, 300, 1.0f, SceneType::WaitingRoom);
    _player2Entity =
        EntityFactory::createText(registry, "2. ...", 320, 340, 1.0f, SceneType::WaitingRoom);
    _player3Entity =
        EntityFactory::createText(registry, "3. ...", 320, 380, 1.0f, SceneType::WaitingRoom);
    _player4Entity =
        EntityFactory::createText(registry, "4. ...", 320, 420, 1.0f, SceneType::WaitingRoom);

    _instructionEntity = EntityFactory::createText(registry, "Waiting for other players...", 200,
                                                   500, 1.0f, SceneType::WaitingRoom);
    _backInstructionEntity =
        EntityFactory::createText(registry, "ESC: Leave | BKSP: Delete | L: Launch | C: Chat", 200,
                                  550, 0.8f, SceneType::WaitingRoom);

    // Temporary chat text entity
    _chatTextEntity =
        EntityFactory::createText(registry, "", 50, 450, 0.6f, SceneType::WaitingRoom);

    _lobby.onGameStart([this](uint16_t udpPort) {
        std::cout << "[WaitingRoomScene] Game starting on UDP port " << udpPort << "!" << std::endl;
        _gamePort = udpPort;
        _shouldStartGame = true;
    });

    _lobby.onLobbyDeleted([this]() {
        std::cout << "[WaitingRoomScene] Lobby has been deleted." << std::endl;
        _shouldReturnToMenu = true;
    });

    // Chat Callback
    _lobby.onLobbyChat([this](const std::string &name, const std::string &msg) {
        std::stringstream ss;
        ss << "[" << name << "]: " << msg;
        _chatHistory.push_back(ss.str());
        // Keep only last 5 messages
        if (_chatHistory.size() > 5) {
            _chatHistory.erase(_chatHistory.begin());
        }
    });
}

void WaitingRoomScene::onExit(Registry &registry) {
    std::cout << "Exiting Waiting Room Scene" << std::endl;
    _lobby.onGameStart(nullptr);
    _lobby.onLobbyDeleted(nullptr);
    _lobby.onLobbyChat(nullptr);
}

void WaitingRoomScene::tick_run(Registry &registry) {
    if (_shouldReturnToMenu) {
        std::cout << "[WaitingRoom] Returning to Main Menu (Lobby deleted)" << std::endl;
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    updatePlayerList(registry);
    updateChatDisplay(registry);

    if (_shouldStartGame && _gamePort != 0) {
        std::cout << "[WaitingRoom] Switching to GameScene..." << std::endl;
        _sceneManager->switchScene(std::make_unique<GameScene>(
            _graphical, _lobby, _inputManager, _factory, _host, _gamePort, _playerName));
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
            std::cout << "[WaitingRoom] Requesting to delete lobby " << (int)currentLobby->id
                      << std::endl;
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
            if (playerCount > 1) {
                std::cout << "Launching game..." << std::endl;
                _lobby.launchGame(currentLobby->id);
            }
        }
    }

    // Temporary chat test input
    if (_inputManager.isKeyJustPressed('C')) {
        _lobby.sendChat("Hello!"); // need to map the keyboard
    }
}

void WaitingRoomScene::updatePlayerList(Registry &registry) {
    const auto *currentLobby = _lobby.getCurrentLobby();
    if (!currentLobby)
        return;

    auto &textComponents = registry.get_components<component::Text>();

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
        if (playerCount == 1) {
            textComponents[_instructionEntity]->content = "Waiting for other players...";
        } else {
            textComponents[_instructionEntity]->content = "Press L to launch game";
        }
    }
}

void WaitingRoomScene::updateChatDisplay(Registry &registry) {
    auto &textComponents = registry.get_components<component::Text>();
    if (_chatTextEntity < textComponents.size() && textComponents[_chatTextEntity].has_value()) {
        std::stringstream ss;
        for (const auto &msg : _chatHistory) {
            ss << msg << "\n";
        }
        textComponents[_chatTextEntity]->content = ss.str();
    }
}

} // namespace scene
} // namespace ecs