/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Client - Main client application with global ECS registry
*/

#ifndef BOMBERMAN_CLIENT_HPP_
#define BOMBERMAN_CLIENT_HPP_

#include <memory>
#include <string>

#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Scrolling.hpp"
//#include "../../Lib/Graphical/GraphicalLibrary.hpp"
//#include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "../../Lib/Network/Asio/AsioNetworkFactory.hpp"

namespace bomberman {

class Client {
  public:
    Client(const std::string &host = "127.0.0.1", uint16_t port = 8081);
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

} // namespace bomberman

#endif /* !BOMBERMAN_CLIENT_HPP_ */
