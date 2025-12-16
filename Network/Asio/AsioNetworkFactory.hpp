#ifndef ASIO_NETWORK_FACTORY_HPP
#define ASIO_NETWORK_FACTORY_HPP

#include "../Interface/INetworkFactory.hpp"
#include "AsioClient.hpp"
#include "AsioServer.hpp"
#include "AsioTcpClient.hpp"
#include "AsioTcpServer.hpp"

namespace network {

    class AsioNetworkFactory : public INetworkFactory {
    public:
        IClientPtr createClient() override {
            return std::make_unique<AsioClient>();
        }

        IServerPtr createServer() override {
            return std::make_unique<AsioServer>();
        }

        ITcpClientPtr createTcpClient() override {
            return std::make_unique<AsioTcpClient>();
        }

        ITcpServerPtr createTcpServer() override {
            return std::make_unique<AsioTcpServer>();
        }
    };

}

#endif