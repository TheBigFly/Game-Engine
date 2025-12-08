#ifndef ITCP_CLIENT_HPP
#define ITCP_CLIENT_HPP

#include <string>
#include <functional>
#include <memory>
#include <vector>
#include <cstdint>

namespace network {

    class ITcpClient {
    public:
        using ReceiveCallback = std::function<void(const std::vector<uint8_t>&)>;
        using ConnectCallback = std::function<void()>;
        using DisconnectCallback = std::function<void()>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~ITcpClient() = default;

        virtual bool connect(const std::string& host, uint16_t port) = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        virtual void send(const std::vector<uint8_t>& data) = 0;

        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;
    };

    using ITcpClientPtr = std::unique_ptr<ITcpClient>;

}

#endif