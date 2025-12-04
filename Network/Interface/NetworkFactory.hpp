#ifndef NETWORK_FACTORY_HPP
#define NETWORK_FACTORY_HPP

#include <memory>
#include "IClient.hpp"
#include "IServer.hpp"

namespace network {

    class INetworkFactory {
    public:
        virtual ~INetworkFactory() = default;

        virtual IClientPtr createClient() = 0;
        virtual IServerPtr createServer() = 0;
    };

    using INetworkFactoryPtr = std::unique_ptr<INetworkFactory>;
}

#endif
