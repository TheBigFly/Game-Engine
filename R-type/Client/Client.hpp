/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Client - Main client application with global ECS registry
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <memory>
#include <string>

#include "Ecs/Registry/Registry.hpp"
#include "Ecs/Systems/Sys_Scrolling.hpp"
// #include "../../Lib/Graphical/GraphicalLibrary.hpp"
// #include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Asio/AsioNetworkFactory.hpp"
#include "SceneManager.hpp"

class Client {
  public:
    Client(const std::string &host = "127.0.0.1", uint16_t port = 8080);
    ~Client();
    void run();

  private:
    void initializeRegistry();
    void initializeSystems();

    Registry _registry;

    std::unique_ptr<graphical_rtype::IGraphicalLIbrary> _graphical;
    std::unique_ptr<InputManager> _inputManager;
    std::unique_ptr<SceneManager> _sceneManager;
    std::unique_ptr<LobbyClient> _lobbyClient;

    std::shared_ptr<ecs::system::Scrolling> _scrollingSystem;

    network::AsioNetworkFactory _factory;
    std::string _host;
    uint16_t _port;
};

#endif /* !CLIENT_HPP_ */