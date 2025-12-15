#include "MainMenuScene.hpp"
#include "CreateLobbyScene.hpp"
#include "LobbyListScene.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Button.hpp"
#include "../Components/Comp_Text.hpp"
#include "../Components/Comp_Drawable.hpp"
#include <functional>
#include <iostream>

namespace ecs {
namespace scene {

namespace {
    constexpr int BTN_CREATE_LOBBY = 1;
    constexpr int BTN_JOIN_LOBBY = 2;
    constexpr int BTN_REFRESH_LIST = 3;
    constexpr int ESCAPE = 36;
}

MainMenuScene::MainMenuScene(graphical_rtype::GraphicalLibrary& _graphical,
                             LobbyClient& lobby,
                             network::INetworkFactory& factory,
                             const std::string& host)
    : _graphical(_graphical), _lobby(lobby), _factory(factory), _host(host)
{
    _registry = std::make_unique<Registry>();

    _registry->register_component<ecs::component::Position>();
    _registry->register_component<ecs::component::Button>();
    _registry->register_component<ecs::component::Text>();
    _registry->register_component<ecs::component::Drawable>();

    _buttonSystem = std::make_unique<ecs::system::ButtonInteraction>(_graphical);
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
    _drawTextSystem = std::make_unique<ecs::system::DrawText>(_graphical);
}

void MainMenuScene::onEnter() {
    std::cout << "Entering Main Menu Scene" << std::endl;

    _previousKeyState[ESCAPE] = _graphical.isBeingPressed(ESCAPE);
    if (!_entitiesCreated) {
        _titleEntity = createTextEntity("R-TYPE LOBBY", 300, 100, 2.0f);

        if (_lobby.isConnected()) {
            _createButtonEntity = createButtonEntity("Create Lobby", 300, 250, BTN_CREATE_LOBBY);
            _joinButtonEntity = createButtonEntity("Join Lobby", 300, 320, BTN_JOIN_LOBBY);
            _refreshButtonEntity = createButtonEntity("Refresh List", 300, 390, BTN_REFRESH_LIST);

            _buttonSystem->registerCallback(BTN_CREATE_LOBBY,
                std::bind(&MainMenuScene::onCreateLobbyClicked, this));
            _buttonSystem->registerCallback(BTN_JOIN_LOBBY,
                std::bind(&MainMenuScene::onJoinLobbyClicked, this));
            _buttonSystem->registerCallback(BTN_REFRESH_LIST,
                std::bind(&MainMenuScene::onRefreshListClicked, this));

            _instructionEntity = createTextEntity("Press ESC to quit", 250, 500, 0.8f);

            _sprite1Entity = createSpriteEntity("r-typesheet30a.gif", 50, 50, 800, 600, 33, 33, 0, 0, 2.0f);
            _sprite2Entity = createSpriteEntity("r-typesheet30a.gif", 700, 50, 800, 600, 33, 33, 33, 0, 2.0f);
        } else {
            _instructionEntity = createTextEntity("Connecting to server...", 250, 300, 1.0f);
        }

        _entitiesCreated = true;
    }
}

void MainMenuScene::onExit() {
    std::cout << "Exiting Main Menu Scene" << std::endl;
    _buttonSystem->clearCallbacks();
}

void MainMenuScene::update(float deltaTime) {
    _lobby.update();

    if (wasKeyJustPressed(ESCAPE)) {
        std::cout << "ESC pressed, closing window..." << std::endl;
        _graphical.closeWindow();
        return;
    }

    _buttonSystem->tick_run(*_registry);
    if (_requestCreateLobby) {
        _requestCreateLobby = false;
        _sceneManager->switchScene(
            std::make_unique<CreateLobbyScene>(_graphical, _lobby, _factory, _host)
        );
    }
    if (_requestLobbyClicked) {
        _requestLobbyClicked = false;
        _sceneManager->switchScene(
            std::make_unique<LobbyListScene>(_graphical, _lobby, _factory, _host)
        );
    }
}

void MainMenuScene::render() {
    _graphical.clearWindow();
    _drawSpriteSystem->tick_run(*_registry);
    _drawTextSystem->tick_run(*_registry);
    _graphical.display_game_window();
}

void MainMenuScene::onCreateLobbyClicked() {
    std::cout << "Create Lobby clicked!" << std::endl;
    _requestCreateLobby = true;
    //_sceneManager->switchScene(std::make_unique<CreateLobbyScene>(_graphical, _lobby, _factory, _host));
}

void MainMenuScene::onJoinLobbyClicked() {
    std::cout << "Join Lobby clicked!" << std::endl;
    _requestLobbyClicked = true;
    //_sceneManager->switchScene(std::make_unique<LobbyListScene>(_graphical, _lobby, _factory, _host));
}

void MainMenuScene::onRefreshListClicked() {
    std::cout << "Refresh List clicked!" << std::endl;
}

size_t MainMenuScene::createTextEntity(const std::string& text, float x, float y, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, scale));
    return entity;
}

size_t MainMenuScene::createButtonEntity(const std::string& text, float x, float y,
                                          int buttonId, float width, float height, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Button>(entity, ecs::component::Button(width, height, buttonId));
    _registry->add_component<ecs::component::Text>(entity, ecs::component::Text(text, 30, scale));
    return entity;
}

size_t MainMenuScene::createSpriteEntity(const std::string& texturePath, float x, float y,
                                          int width, int height, int rect_h, int rect_w,
                                          int left_corner_w, int left_corner_h, float scale) {
    size_t entity = _registry->spawn_entity();
    _registry->add_component<ecs::component::Position>(entity, ecs::component::Position(x, y));
    _registry->add_component<ecs::component::Drawable>(entity,
        ecs::component::Drawable(texturePath, 0, width, height, rect_h, rect_w,
                                 left_corner_w, left_corner_h, scale));
    return entity;
}

bool MainMenuScene::wasKeyJustPressed(int key) {
    bool currentState = _graphical.isBeingPressed(key);
    bool previousState = _previousKeyState[key];
    _previousKeyState[key] = currentState;
    return currentState && !previousState;
}

}
}