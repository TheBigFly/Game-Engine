/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Client
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_
    #include "LobbyClient.hpp"
    #include "Graphical/GraphicalLibrary.hpp"
    #include "SceneManager.hpp"
    #include "../Network/Asio/AsioNetworkFactory.hpp"
    #include <memory>
    #include <string>


class Client {
    public:
        Client(const std::string& host = "127.0.0.1", uint16_t port = 8080);
        ~Client();
        void run();

    protected:
    private:
        std::unique_ptr<LobbyClient> _lobbyClient;
        std::unique_ptr<graphical_rtype::GraphicalLibrary> _graphical;
        std::unique_ptr<SceneManager> _sceneManager;
        network::AsioNetworkFactory factory;
        uint16_t port;
        std::string host;

};

#endif /* !CLIENT_HPP_ */