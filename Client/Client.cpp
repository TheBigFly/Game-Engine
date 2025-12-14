/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Client
*/

#include "Client.hpp"
#include "MainMenuScene.hpp"
#include <thread>
#include <chrono>

Client::Client()
{
    this->_lobbyClient = std::make_unique<LobbyClient>(this->factory);
    this->_graphical = std::make_unique<graphical_rtype::GraphicalLibrary>();
    this->_graphical->createWindow(1080, 1920, "My_window");
    this->_lobby = std::make_unique<Lobby>(this->_graphical);
}

Client::~Client()
{
}

void Client::run()
{
    try {
        if (!this->_lobbyClient->connect(this->host, this->port)) {
            std::cerr << "Failed to connect to lobby server" << std::endl;
            return;
        }

        this->_scenemanager = std::make_unique<SceneManager>();
        this->_scenemanager->switchScene(std::make_unique<ecs::scene::MainMenuScene>(this->_graphical, this->_lobby));

        while (this->_graphical->isOpen()) {
            this->_graphical->pollEvents();
            this->_scenemanager->update(0.016f);
            this->_scenemanager->render();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
        this->_lobbyClient->disconnect();
        std::cout << "Disconnected from lobby server" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return;
    }
}