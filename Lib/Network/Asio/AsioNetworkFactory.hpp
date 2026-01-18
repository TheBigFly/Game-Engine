#ifndef ASIO_NETWORK_FACTORY_HPP
#define ASIO_NETWORK_FACTORY_HPP

#include "../Interface/INetworkFactory.hpp"

namespace network {

class AsioNetworkFactory : public INetworkFactory {
  public:
    AsioNetworkFactory() = default;
    virtual ~AsioNetworkFactory() = default; 

    IClientPtr createClient() override;
    IServerPtr createServer() override;
    ITcpClientPtr createTcpClient() override;
    ITcpServerPtr createTcpServer() override;
};

} // namespace network

#endif