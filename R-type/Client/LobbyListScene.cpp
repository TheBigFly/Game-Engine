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

#include "Ecs/Components/Comp_Button.hpp"
#include "Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int LOBBY_BUTTON_BASE_ID = 1000;
} // namespace

LobbyListScene::LobbyListScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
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

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::LobbyList);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::LobbyList);

    auto winSize = _graphical.getWindowSize();
    float winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.5f;
        return (winW - textWidth) / 2.0f;
    };

    _titleEntity =
        EntityFactory::createText(registry, "AVAILABLE LOBBIES", centerX("AVAILABLE LOBBIES", 2.3f),
                                  50, 2.0f, SceneType::LobbyList);

    _instructionEntity = EntityFactory::createText(registry, "Click on a lobby to join",
                                                   centerX("Click on a lobby to join", 0.8f), 120,
                                                   0.8f, SceneType::LobbyList);

    _backInstructionEntity =
        EntityFactory::createText(registry, "Press ESC to go back | Press R to refresh",
                                  centerX("Press ESC to go back | Press R to refresh", 0.8f), 550,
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

    _refreshTimer += 1.0f / 60.0f; // Approximate delta time at 60 FPS
    if (_refreshTimer >= REFRESH_INTERVAL || _inputManager.isKeyJustPressed('R')) {
        _refreshTimer = 0.0f;
        refreshLobbyList(registry);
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

void LobbyListScene::refreshLobbyList(Registry &registry) {
    clearLobbyEntities(registry);

    const auto &lobbies = _lobby.getLobbies();

    auto winSize = _graphical.getWindowSize();
    float winW = WINDOW_WIDTH;
    float buttonWidth = 400.0f;
    float buttonCenterX = (winW - buttonWidth) / 2.0f + 30.0f;

    float startY = 180.0f;
    float spacing = 80.0f;
    int buttonId = LOBBY_BUTTON_BASE_ID;

    for (const auto &lobbyInfo : lobbies) {
        std::ostringstream oss;
        std::string lobbyName = lobbyInfo.getName();
        if (!lobbyName.empty()) {
            oss << lobbyName << " - ";
        } else {
            oss << "Lobby #" << static_cast<int>(lobbyInfo.id) << " - ";
        }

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

        size_t entity =
            EntityFactory::createButton(registry, oss.str(), buttonCenterX, startY, buttonId,
                                        buttonWidth, 26.0f, component::SceneType::LobbyList);
        EntityFactory::createButtonSprite(registry, "R-type/Client/Assets/sprites/Menu_buttons.png",
                                          (winW - buttonWidth) / 2, startY - 10, 61, 26, 61, 26,
                                          448, 269, 5, buttonWidth / WINDOW_WIDTH,
                                          component::SceneType::LobbyList);

        _lobbyEntities.push_back(entity);
        _buttonToLobbyId[buttonId] = lobbyInfo.id;

        buttonId++;
        startY += spacing;

        if (_lobbyEntities.size() >= 5) {
            break;
        }
    }

    if (lobbies.empty()) {
        std::string noLobbiesText = "No lobbies available. Press R to refresh.";
        float textWidth = noLobbiesText.length() * 24 * 1.0f * 0.5f;
        float textCenterX = (winW - textWidth) / 1.8f;
        size_t noLobbiesEntity = EntityFactory::createText(
            registry, noLobbiesText, textCenterX, 250, 1.0f, component::SceneType::LobbyList);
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
            std::string playerName = _lobby.getPlayerName();
            if (playerName.empty()) {
                playerName = "Player";
            }
            _lobby.joinLobby(lobbyId, playerName);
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