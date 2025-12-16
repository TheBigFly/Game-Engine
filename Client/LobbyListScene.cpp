#include "LobbyListScene.hpp"
#include "../Components/Comp_Button.hpp"
#include "../Components/Comp_Drawable.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Text.hpp"
#include "MainMenuScene.hpp"
#include "WaitingRoomScene.hpp"
#include <iostream>
#include <sstream>

namespace ecs {
namespace scene {

namespace {
constexpr int ESCAPE = 36;
constexpr int R = 13;
} // namespace

LobbyListScene::LobbyListScene(graphical_rtype::GraphicalLibrary &_graphical, LobbyClient &lobby,
                               network::INetworkFactory &factory, const std::string &host)
    : _graphical(_graphical), _lobby(lobby), _factory(factory), _host(host) {
    _registry = std::make_unique<Registry>();
    _registry->register_component<ecs::component::Position>();
    _registry->register_component<ecs::component::Text>();
    _registry->register_component<ecs::component::Button>();
    _registry->register_component<ecs::component::Drawable>();

    _drawTextSystem = std::make_unique<ecs::system::TextRenderer>(_graphical);
    _buttonSystem = std::make_unique<ecs::system::ButtonInteraction>(_graphical);
}

void LobbyListScene::onEnter() {
    std::cout << "Entering Lobby List Scene" << std::endl;

    if (!_entitiesCreated) {
        _titleEntity = createTextEntity("AVAILABLE LOBBIES", 250, 50, 2.0f);
        _instructionEntity = createTextEntity("Click on a lobby to join", 220, 120, 0.8f);
        _backInstructionEntity =
            createTextEntity("Press ESC to go back | Press R to refresh", 150, 550, 0.8f);

        _entitiesCreated = true;
    }

    _lobby.onLobbyJoined(std::bind(&LobbyListScene::onLobbyJoined, this, std::placeholders::_1));

    refreshLobbyList();
}

void LobbyListScene::onExit() {
    std::cout << "Exiting Lobby List Scene" << std::endl;
    _lobby.onLobbyJoined(nullptr);
    _buttonSystem->clearCallbacks();
}

void LobbyListScene::update(float deltaTime) {
    _lobby.update();

    if (wasKeyJustPressed(ESCAPE)) {
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _factory, _host));
        return;
    }

    if (wasKeyJustPressed(R)) {
        refreshLobbyList();
    }

    _buttonSystem->tick_run(*_registry);
    if (_requestWatingRoom) {
        _requestWatingRoom = false;
        _sceneManager->switchScene(
            std::make_unique<WaitingRoomScene>(_graphical, _lobby, _factory, _host, "Player"));
    }
}

void LobbyListScene::render() {
    _graphical.clearWindow();
    _drawTextSystem->tick_run(*_registry);
    _graphical.display_game_window();
}

void LobbyListScene::refreshLobbyList() {
    for (size_t entity : _lobbyEntities) {
        _registry->kill_entity(entity);
    }
    _lobbyEntities.clear();
    _buttonToLobbyId.clear();

    const auto &lobbies = _lobby.getLobbies();

    float startY = 180.0f;
    float spacing = 80.0f;
    int buttonId = 1000;

    for (const auto &lobbyInfo : lobbies) {
        std::ostringstream oss;
        oss << "Lobby #" << (int)lobbyInfo.id << " - ";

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

        size_t entity = createButtonEntity(oss.str(), 200, startY, buttonId, 400.0f, 60.0f, 1.0f);
        _lobbyEntities.push_back(entity);

        _buttonToLobbyId[buttonId] = lobbyInfo.id;

        _buttonSystem->registerCallback(
            buttonId, std::bind(&LobbyListScene::onLobbyClicked, this, lobbyInfo.id));

        buttonId++;
        startY += spacing;

        if (_lobbyEntities.size() >= 5) {
            break;
        }
    }

    if (lobbies.empty()) {
        size_t noLobbiesEntity =
            createTextEntity("No lobbies available. Press R to refresh.", 150, 250, 1.0f);
        _lobbyEntities.push_back(noLobbiesEntity);
    }
}

void LobbyListScene::onLobbyClicked(uint8_t lobbyId) {
    std::cout << "Joining lobby #" << (int)lobbyId << std::endl;
    _lobby.joinLobby(lobbyId);
}

void LobbyListScene::onLobbyJoined(const network::lobby::LobbyData &lobbyInfo) {
    std::cout << "Lobby joined! Switching to waiting room..." << std::endl;
    _requestWatingRoom = true;
    //_sceneManager->switchScene(std::make_unique<WaitingRoomScene>(_graphical, _lobby, _factory,
    //_host, "Player"));
}

bool LobbyListScene::wasKeyJustPressed(int key) {
    bool currentState = _graphical.isBeingPressed(key);
    bool previousState = _previousKeyState[key];
    _previousKeyState[key] = currentState;
    return currentState && !previousState;
}

size_t LobbyListScene::createTextEntity(const std::string &text, float x, float y, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, scale));
    return entity;
}

size_t LobbyListScene::createButtonEntity(const std::string &text, float x, float y, int buttonId,
                                          float width, float height, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Button>(
        entity, ecs::component::Button(width, height, buttonId));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, 30, scale));
    return entity;
}

} // namespace scene
} // namespace ecs