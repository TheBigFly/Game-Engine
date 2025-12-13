/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Client
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_
    #include "LobbyClient.hpp"
    #include "GraphicalLibrary.hpp"
    #include "SceneManager.hpp"
    #include "AsioNetworkFactory.hpp"
    #include "Lobby.hpp"
    #include "Registry.hpp"
    #include <memory>


class Client {
    public:
        Client();
        ~Client();
        void run();

    protected:
    private:
        std::unique_ptr<LobbyClient> _lobbyClient;
        std::unique_ptr<graphical_rtype::GraphicalLibrary> _graphical;
        std::unique_ptr<Lobby> _lobby;
        std::unique_ptr<SceneManager> _scenemanager;
        network::AsioNetworkFactory factory;
        uint16_t port;
        std::string host;

};

#endif /* !CLIENT_HPP_ */