#ifndef INETWORK_FACTORY_HPP
#define INETWORK_FACTORY_HPP

#include <memory>
#include "IClient.hpp"
#include "IServer.hpp"
#include "ITcpClient.hpp"
#include "ITcpServer.hpp"

namespace network {

    class INetworkFactory {
    public:
        virtual ~INetworkFactory() = default;

        virtual IClientPtr createClient() = 0;
        virtual IServerPtr createServer() = 0;

        virtual ITcpClientPtr createTcpClient() = 0;
        virtual ITcpServerPtr createTcpServer() = 0;
    };

    using INetworkFactoryPtr = std::unique_ptr<INetworkFactory>;
}

#endif