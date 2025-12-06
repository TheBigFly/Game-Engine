#ifndef ASIO_NETWORK_FACTORY_HPP
#define ASIO_NETWORK_FACTORY_HPP

#include "../Interface/NetworkFactory.hpp"
#include "AsioClient.hpp"
#include "AsioServer.hpp"

namespace network {

    class AsioNetworkFactory : public INetworkFactory {
    public:
        IClientPtr createClient() override {
            return std::make_unique<AsioClient>();
        }

        IServerPtr createServer() override {
            return std::make_unique<AsioServer>();
        }
    };
}

#endif

feat(network): implement AsioServer with client management and broadcast
