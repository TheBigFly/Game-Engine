#ifndef ISERVER_HPP
#define ISERVER_HPP

#include <string>
#include <functional>
#include <memory>
#include <cstdint>
#include <vector>
#include "../Protocol/Packet.hpp"

namespace network {

    using ClientId = uint32_t;

    class IServer {
    public:
        using ReceiveCallback = std::function<void(ClientId, const Packet&)>;
        using ConnectCallback = std::function<void(ClientId)>;
        using DisconnectCallback = std::function<void(ClientId)>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~IServer() = default;

        virtual bool start(uint16_t port) = 0;
        virtual void stop() = 0;
        virtual bool isRunning() const = 0;

        virtual void send(ClientId client, const Packet& packet) = 0;
        virtual void broadcast(const Packet& packet) = 0;
        virtual void broadcastExcept(ClientId excluded, const Packet& packet) = 0;

        virtual void kick(ClientId client) = 0;
        virtual bool isClientConnected(ClientId client) const = 0;
        virtual std::vector<ClientId> getConnectedClients() const = 0;
        virtual size_t getClientCount() const = 0;

        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;
    };

    using IServerPtr = std::unique_ptr<IServer>;
}

#endif