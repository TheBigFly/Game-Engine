#include "AsioNetworkFactory.hpp"
#include "AsioClient.hpp"
#include "AsioServer.hpp"
#include "AsioTcpClient.hpp"
#include "AsioTcpServer.hpp"

namespace network {

    IClientPtr AsioNetworkFactory::createClient() {
        return std::make_unique<AsioClient>();
    }

    IServerPtr AsioNetworkFactory::createServer() {
        return std::make_unique<AsioServer>();
    }

    ITcpClientPtr AsioNetworkFactory::createTcpClient() {
        return std::make_unique<AsioTcpClient>();
    }

    ITcpServerPtr AsioNetworkFactory::createTcpServer() {
        return std::make_unique<AsioTcpServer>();
    }

}
