#ifndef ASIO_TCP_SERVER_HPP
#define ASIO_TCP_SERVER_HPP

#include "../Interface/ITcpServer.hpp"
#include <asio.hpp>
#include <queue>
#include <mutex>
#include <atomic>
#include <array>
#include <unordered_map>
#include <memory>

namespace network {

    class AsioTcpServer : public ITcpServer {
    public:
        AsioTcpServer();
        ~AsioTcpServer() override;

        bool start(uint16_t port) override;
        void stop() override;
        bool isRunning() const override;

        void send(TcpClientId client, const std::vector<uint8_t>& data) override;
        void broadcast(const std::vector<uint8_t>& data) override;
        void broadcastExcept(TcpClientId excluded, const std::vector<uint8_t>& data) override;

        void kick(TcpClientId client) override;
        bool isClientConnected(TcpClientId client) const override;
        std::vector<TcpClientId> getConnectedClients() const override;
        size_t getClientCount() const override;

        void poll() override;

        void onReceive(ReceiveCallback callback) override;
        void onConnect(ConnectCallback callback) override;
        void onDisconnect(DisconnectCallback callback) override;
        void onError(ErrorCallback callback) override;

    private:
        struct ClientSession {
            asio::ip::tcp::socket socket;
            TcpClientId id;
            std::array<uint8_t, 4> sizeBuffer;
            std::vector<uint8_t> dataBuffer;
            bool connected = true;

            explicit ClientSession(asio::io_context& ctx, TcpClientId clientId)
                : socket(ctx), id(clientId) {}
        };

        void startAccept();
        void startReceive(std::shared_ptr<ClientSession> session);
        void processReceivedMessages();
        void processPendingDisconnects();
        void removeClient(TcpClientId clientId);
        void sendToClient(std::shared_ptr<ClientSession> session, const std::vector<uint8_t>& data);

        asio::io_context _ioContext;
        std::unique_ptr<asio::ip::tcp::acceptor> _acceptor;

        std::unordered_map<TcpClientId, std::shared_ptr<ClientSession>> _clients;
        mutable std::mutex _clientsMutex;
        TcpClientId _nextClientId = 1;

        struct ReceivedMessage {
            TcpClientId clientId;
            std::vector<uint8_t> data;
        };
        std::queue<ReceivedMessage> _receivedMessages;
        std::mutex _queueMutex;

        std::vector<TcpClientId> _pendingDisconnects;
        std::mutex _disconnectMutex;

        ReceiveCallback _receiveCallback;
        ConnectCallback _connectCallback;
        DisconnectCallback _disconnectCallback;
        ErrorCallback _errorCallback;

        std::atomic<bool> _running{false};
    };

}

#endif