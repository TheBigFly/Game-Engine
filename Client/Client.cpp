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
#include <iostream>

Client::Client(const std::string& host, uint16_t port) : host(host), port(port)
{
    this->_graphical = std::make_unique<graphical_rtype::GraphicalLibrary>();
    this->_graphical->createWindow(800, 600, "R-Type Lobby");

    this->_lobbyClient = std::make_unique<LobbyClient>(this->factory);

    this->_sceneManager = std::make_unique<SceneManager>();
}

Client::~Client()
{
}

void Client::run()
{
    try {
        std::cout << "Connecting to lobby server at " << this->host << ":" << this->port << std::endl;

        if (!this->_lobbyClient->connect(this->host, this->port)) {
            std::cerr << "Failed to connect to lobby server" << std::endl;
            return;
        }

        std::cout << "Connected to lobby server!" << std::endl;

        this->_sceneManager->switchScene(std::make_unique<ecs::scene::MainMenuScene>(*this->_graphical, *this->_lobbyClient));

        auto lastTime = std::chrono::steady_clock::now();

        while (this->_graphical->isOpen() && this->_sceneManager->hasScene()) {
            auto currentTime = std::chrono::steady_clock::now();
            float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
            lastTime = currentTime;

            this->_graphical->pollEvents();

            // Update lobby client
            this->_lobbyClient->update();

            // Update and render current scene
            this->_sceneManager->update(deltaTime);
            this->_sceneManager->render();

            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }

        this->_lobbyClient->disconnect();
        std::cout << "Disconnected from lobby server" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return;
    }
}