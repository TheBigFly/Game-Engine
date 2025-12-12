#ifndef ASIO_NETWORK_FACTORY_HPP
#define ASIO_NETWORK_FACTORY_HPP

#include "../Interface/INetworkFactory.hpp"
#include "../../Server/LobbyManager.hpp" 

namespace network {

    class AsioNetworkFactory : public INetworkFactory {
    public:
        IClientPtr createClient() override {
            return nullptr;
        }

        IServerPtr createServer() override {
            return nullptr;
        }

        ITcpClientPtr createTcpClient() override {
            return nullptr;
        }

        ITcpServerPtr createTcpServer() override {
            // Polymorphism: LobbyManager inherits AsioTcpServer which inherits ITcpServer
            return std::make_unique<server::LobbyManager>();
        }
    };

}

#endif