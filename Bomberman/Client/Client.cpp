/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Client - Main client application implementation
*/

#include <chrono>
#include <iostream>
#include <thread>

#include "../../Lib/Ecs/Components/Comp_Button.hpp"
#include "../../Lib/Ecs/Components/Comp_DeltaTime.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_Sound.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Systems/Sys_ButtonInteraction.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawBackground.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawSprite.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawText.hpp"
#include "../../Lib/Ecs/Systems/Sys_Scrolling.hpp"
#include "../../Lib/Ecs/Systems/Sys_Sound.hpp"
#include "Client.hpp"
#include "MainMenuScene.hpp"

namespace bomberman {

Client::Client(const std::string &host, uint16_t port) : _host(host), _port(port) {
    _graphical = std::make_unique<graphical_rtype::GraphicalLibrary>();
    _graphical->createWindow(800, 600, "Bomberman");

    initializeRegistry();
    initializeSystems();

    _inputManager = std::make_unique<InputManager>(*_graphical);
    _lobbyClient = std::make_unique<LobbyClient>(_factory);
    _sceneManager = std::make_unique<SceneManager>(_registry);
}

Client::~Client() {}

void Client::initializeRegistry() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Text>();
    _registry.register_component<ecs::component::Button>();
    _registry.register_component<ecs::component::Drawable>();
    _registry.register_component<ecs::component::DeltaTime>();
    _registry.register_component<ecs::component::SceneEntity>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Scrolling>();
    _registry.register_component<ecs::component::Sound>();

    size_t dtEntity = _registry.spawn_entity();
    _registry.add_component<ecs::component::DeltaTime>(dtEntity, ecs::component::DeltaTime{});
}

void Client::initializeSystems() {
    auto &systemManager = _registry.get_system_manager();

    _scrollingSystem = std::make_shared<ecs::system::Scrolling>();
    systemManager.add_system(_scrollingSystem);
    systemManager.add_system(std::make_shared<ecs::system::DrawBackground>(*_graphical));
    systemManager.add_system(std::make_shared<ecs::system::ButtonInteraction>(*_graphical));
    systemManager.add_system(std::make_shared<ecs::system::DrawSprite>(*_graphical));
    systemManager.add_system(std::make_shared<ecs::system::TextRenderer>(*_graphical));
    systemManager.add_system(std::make_shared<ecs::system::Sound>(*_graphical));
}

void Client::run() {
    try {
        std::cout << "Connecting to Bomberman lobby server at " << _host << ":" << _port
                  << std::endl;

        if (!_lobbyClient->connect(_host, _port)) {
            std::cerr << "Failed to connect to Bomberman lobby server" << std::endl;
            return;
        }

        std::cout << "Connected to Bomberman lobby server!" << std::endl;

        _sceneManager->switchScene(std::make_unique<bomberman::scene::MainMenuScene>(
            *_graphical, *_lobbyClient, *_inputManager, _factory, _host));

        auto lastTime = std::chrono::steady_clock::now();

        while (_graphical->isOpen() && _sceneManager->hasScene()) {
            auto currentTime = std::chrono::steady_clock::now();
            float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
            lastTime = currentTime;

            auto &dtComponents = _registry.get_components<ecs::component::DeltaTime>();
            if (dtComponents.size() > 0 && dtComponents[0].has_value()) {
                dtComponents[0]->value = deltaTime;
            }

            if (_scrollingSystem) {
                _scrollingSystem->setDeltaTime(deltaTime);
            }

            _graphical->pollEvents();
            _inputManager->update();
            _lobbyClient->update();
            _sceneManager->tick_run(_registry);
            _graphical->clearWindow();
            _registry.get_system_manager().run(_registry);
            _sceneManager->render(_registry);
            _graphical->display_game_window();
            _graphical->soundUpdate();
            _sceneManager->processPendingSwitch(_registry);

            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }

        _lobbyClient->disconnect();
        std::cout << "Disconnected from Bomberman lobby server" << std::endl;

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return;
    }
}

} // namespace bomberman
