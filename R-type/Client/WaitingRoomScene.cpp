#include "WaitingRoomScene.hpp"
#include "EntityFactory.hpp"
#include "GameScene.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "MainMenuScene.hpp"

#include "Ecs/Components/Comp_SceneEntity.hpp"
#include "Ecs/Components/Comp_Text.hpp"

#include <iostream>
#include <sstream>

namespace ecs {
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
    _inputManager.trackKey(Key::Tab);

    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
}

void WaitingRoomScene::onEnter(Registry &registry) {
    std::cout << "Entering Waiting Room Scene" << std::endl;

    const auto *currentLobby = _lobby.getCurrentLobby();
    if (!currentLobby) {
        std::cout << "[WaitingRoom] No lobby found, returning to main menu" << std::endl;
        _shouldReturnToMenu = true;
        return;
    }

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::WaitingRoom);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::WaitingRoom);

    _titleEntity =
        EntityFactory::createText(registry, "WAITING ROOM", 200, 50, 2.0f, SceneType::WaitingRoom);
    if (currentLobby) {
        std::ostringstream oss;
        oss << "Lobby #" << static_cast<int>(currentLobby->id);
        _lobbyIdEntity =
            EntityFactory::createText(registry, oss.str(), 300, 100, 1.5f, SceneType::WaitingRoom);

        std::string modeStr = (currentLobby->getGameMode() == network::lobby::GameMode::ENDLESS)
                                  ? "Mode: ENDLESS"
                                  : "Mode: NORMAL";
        _gameModeEntity =
            EntityFactory::createText(registry, modeStr, 300, 140, 1.0f, SceneType::WaitingRoom);
    } else {
        _lobbyIdEntity =
            EntityFactory::createText(registry, "Lobby #?", 300, 100, 1.5f, SceneType::WaitingRoom);
        _gameModeEntity =
            EntityFactory::createText(registry, "Mode: ?", 300, 140, 1.0f, SceneType::WaitingRoom);
    }

    _playersLabelEntity =
        EntityFactory::createText(registry, "Players:", 300, 185, 1.2f, SceneType::WaitingRoom);

    _player1Entity =
        EntityFactory::createText(registry, "1. ...", 320, 220, 1.0f, SceneType::WaitingRoom);
    _player2Entity =
        EntityFactory::createText(registry, "2. ...", 320, 250, 1.0f, SceneType::WaitingRoom);
    _player3Entity =
        EntityFactory::createText(registry, "3. ...", 320, 280, 1.0f, SceneType::WaitingRoom);
    _player4Entity =
        EntityFactory::createText(registry, "4. ...", 320, 310, 1.0f, SceneType::WaitingRoom);

    _instructionEntity = EntityFactory::createText(registry, "Waiting for other players...", 200,
                                                   350, 1.0f, SceneType::WaitingRoom);
    _backInstructionEntity = EntityFactory::createText(
        registry, "ESC: Leave | BKSP: Delete | TAB: Mode | L: Launch | C: Chat", 80, 550, 0.7f,
        SceneType::WaitingRoom);

    // Chat history
    _chatTextEntity =
        EntityFactory::createText(registry, "", 50, 400, 0.6f, SceneType::WaitingRoom);

    // shows what you type
    _chatInputEntity =
        EntityFactory::createText(registry, "", 50, 520, 0.8f, SceneType::WaitingRoom);

    _soundEntity = EntityFactory::createSoundEntity(registry, SceneType::WaitingRoom);

    _lobby.onGameStart([this](uint16_t udpPort, uint8_t levelId) {
        std::cout << "[WaitingRoomScene] Game starting on UDP port " << udpPort << " level "
                  << (int)levelId << "!" << std::endl;
        _gamePort = udpPort;
        _gameLevelId = levelId;
        _shouldStartGame = true;
    });

    _lobby.onLobbyDeleted([this]() {
        std::cout << "[WaitingRoomScene] Lobby has been deleted." << std::endl;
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
    std::cout << "Exiting Waiting Room Scene" << std::endl;
    _lobby.onGameStart(nullptr);
    _lobby.onLobbyDeleted(nullptr);
    _lobby.onLobbyChat(nullptr);
}

void WaitingRoomScene::tick_run(Registry &registry) {
    _frameCount++;

    if (_shouldReturnToMenu) {
        std::cout << "[WaitingRoom] Returning to Main Menu (Lobby deleted)" << std::endl;
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    updatePlayerList(registry);
    updateChatDisplay(registry);

    updateInputDisplay(registry);

    if (_shouldStartGame && _gamePort != 0) {
        std::cout << "[WaitingRoom] Switching to GameScene level " << (int)_gameLevelId << "..."
                  << std::endl;
        _sceneManager->switchScene(std::make_unique<GameScene>(_graphical, _lobby, _inputManager,
                                                               _factory, _host, _gamePort,
                                                               _playerName, _gameLevelId));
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

    if (_inputManager.isKeyJustPressed('C')) {
        _isTyping = true;
        _chatInput.clear();
        std::cout << "[WaitingRoom] Chat mode enabled" << std::endl;
    }

    if (_inputManager.isKeyJustPressed(Key::Tab)) {
        const auto *currentLobby = _lobby.getCurrentLobby();
        if (currentLobby) {
            auto newMode = (currentLobby->getGameMode() == network::lobby::GameMode::NORMAL)
                               ? network::lobby::GameMode::ENDLESS
                               : network::lobby::GameMode::NORMAL;
            _lobby.changeMode(currentLobby->id, newMode);
            EntityFactory::requestSound(registry, _soundEntity, component::Sound_type::KEY);
            std::cout << "[WaitingRoom] Requesting mode change to: "
                      << (newMode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL")
                      << std::endl;
        }
    }
}

void WaitingRoomScene::handleChatInput(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        _isTyping = false;
        _chatInput.clear();
        std::cout << "[WaitingRoom] Chat cancelled" << std::endl;
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        if (!_chatInput.empty()) {
            _lobby.sendChat(_chatInput);
            _chatInput.clear();
        }
        _isTyping = false;
        std::cout << "[WaitingRoom] Message sent, exiting chat mode" << std::endl;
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
    auto &textComponents = registry.get_components<component::Text>();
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

    auto &textComponents = registry.get_components<component::Text>();

    // Update game mode display
    if (_gameModeEntity < textComponents.size() && textComponents[_gameModeEntity].has_value()) {
        std::string modeStr = (currentLobby->getGameMode() == network::lobby::GameMode::ENDLESS)
                                  ? "Mode: ENDLESS"
                                  : "Mode: NORMAL";
        textComponents[_gameModeEntity]->content = modeStr;
    }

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