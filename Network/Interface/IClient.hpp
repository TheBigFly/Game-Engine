#ifndef ICLIENT_HPP
#define ICLIENT_HPP

#include <string>
#include <functional>
#include <memory>
#include <cstdint>
#include "../Protocol/Packet.hpp"

namespace network {

    class IClient {
    public:
        using ReceiveCallback = std::function<void(const Packet&)>;
        using ConnectCallback = std::function<void()>;
        using DisconnectCallback = std::function<void()>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~IClient() = default;

        virtual bool connect(const std::string& host, uint16_t port) = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        virtual void send(const Packet& packet) = 0;

        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;

        virtual uint32_t getClientId() const = 0;
        virtual uint32_t getPing() const = 0;
    };

    using IClientPtr = std::unique_ptr<IClient>;
}

#endif