#ifndef ITCP_SERVER_HPP
#define ITCP_SERVER_HPP

#include <string>
#include <functional>
#include <memory>
#include <vector>
#include <cstdint>

namespace network {

    using TcpClientId = uint32_t;

    class ITcpServer {
    public:
        using ReceiveCallback = std::function<void(TcpClientId, const std::vector<uint8_t>&)>;
        using ConnectCallback = std::function<void(TcpClientId)>;
        using DisconnectCallback = std::function<void(TcpClientId)>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~ITcpServer() = default;

        virtual bool start(uint16_t port) = 0;
        virtual void stop() = 0;
        virtual bool isRunning() const = 0;

        virtual void send(TcpClientId client, const std::vector<uint8_t>& data) = 0;
        virtual void broadcast(const std::vector<uint8_t>& data) = 0;
        virtual void broadcastExcept(TcpClientId excluded, const std::vector<uint8_t>& data) = 0;

        virtual void kick(TcpClientId client) = 0;
        virtual bool isClientConnected(TcpClientId client) const = 0;
        virtual std::vector<TcpClientId> getConnectedClients() const = 0;
        virtual size_t getClientCount() const = 0;

        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;
    };

    using ITcpServerPtr = std::unique_ptr<ITcpServer>;

}

#endif