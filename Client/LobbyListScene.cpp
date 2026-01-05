/*
** EPITECH PROJECT, 2025
** RType
** File description:
** LobbyListScene - Implementation
*/

#include "LobbyListScene.hpp"
#include "EntityFactory.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"

#include "../Ecs/Components/Comp_Button.hpp"
#include "../Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int LOBBY_BUTTON_BASE_ID = 1000;
} // namespace

LobbyListScene::LobbyListScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                               InputManager &inputManager, network::INetworkFactory &factory,
                               const std::string &host)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey('R');
}

void LobbyListScene::onEnter(Registry &registry) {
    std::cout << "Entering Lobby List Scene" << std::endl;

    using namespace ecs::component;

    _titleEntity = EntityFactory::createText(registry, "AVAILABLE LOBBIES", 250, 50, 2.0f,
                                             SceneType::LobbyList);

    _instructionEntity = EntityFactory::createText(registry, "Click on a lobby to join", 220, 120,
                                                   0.8f, SceneType::LobbyList);

    _backInstructionEntity =
        EntityFactory::createText(registry, "Press ESC to go back | Press R to refresh", 150, 550,
                                  0.8f, SceneType::LobbyList);

    _lobby.onLobbyJoined([this](const auto &lobbyInfo) {
        std::cout << "Lobby joined! Switching to waiting room..." << std::endl;
        _lobbyJoined = true;
    });

    refreshLobbyList(registry);
}

void LobbyListScene::onExit(Registry &registry) {
    std::cout << "Exiting Lobby List Scene" << std::endl;
    _lobby.onLobbyJoined(nullptr);
}

void LobbyListScene::tick_run(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    if (_inputManager.isKeyJustPressed('R')) {
        refreshLobbyList(registry);
    }

    handleButtonClicks(registry);

    if (_lobbyJoined) {
        _lobbyJoined = false;
        _sceneManager->switchScene(std::make_unique<WaitingRoomScene>(
            _graphical, _lobby, _inputManager, _factory, _host, "Player"));
    }
}

void LobbyListScene::refreshLobbyList(Registry &registry) {
    clearLobbyEntities(registry);

    const auto &lobbies = _lobby.getLobbies();

    float startY = 180.0f;
    float spacing = 80.0f;
    int buttonId = LOBBY_BUTTON_BASE_ID;

    for (const auto &lobbyInfo : lobbies) {
        std::ostringstream oss;
        oss << "Lobby #" << static_cast<int>(lobbyInfo.id) << " - ";

        if (lobbyInfo.status != 0) {
            oss << "IN GAME";
        } else {
            int playerCount = 0;
            for (int i = 0; i < 4; i++) {
                if (lobbyInfo.playerNames[i][0] != '\0') {
                    playerCount++;
                }
            }
            oss << "WAITING (" << playerCount << "/4)";
        }

        size_t entity = EntityFactory::createButton(registry, oss.str(), 200, startY, buttonId,
                                                    400.0f, 60.0f, component::SceneType::LobbyList);

        _lobbyEntities.push_back(entity);
        _buttonToLobbyId[buttonId] = lobbyInfo.id;

        buttonId++;
        startY += spacing;

        if (_lobbyEntities.size() >= 5) {
            break;
        }
    }

    if (lobbies.empty()) {
        size_t noLobbiesEntity =
            EntityFactory::createText(registry, "No lobbies available. Press R to refresh.", 150,
                                      250, 1.0f, component::SceneType::LobbyList);
        _lobbyEntities.push_back(noLobbiesEntity);
    }
}

void LobbyListScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        int buttonId = buttons[i]->buttonId;
        buttons[i]->wasClicked = false;

        auto it = _buttonToLobbyId.find(buttonId);
        if (it != _buttonToLobbyId.end()) {
            uint8_t lobbyId = it->second;
            std::cout << "Joining lobby #" << static_cast<int>(lobbyId) << std::endl;
            _lobby.joinLobby(lobbyId);
            return;
        }
    }
}

void LobbyListScene::clearLobbyEntities(Registry &registry) {
    for (size_t entity : _lobbyEntities) {
        registry.kill_entity(entity);
    }
    _lobbyEntities.clear();
    _buttonToLobbyId.clear();
}

} // namespace scene
} // namespace ecs