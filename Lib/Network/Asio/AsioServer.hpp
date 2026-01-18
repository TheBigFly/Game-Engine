#ifndef ASIO_SERVER_HPP
#define ASIO_SERVER_HPP

#include <asio.hpp>
#include <atomic>
#include <chrono>
#include <mutex>
#include <queue>
#include <unordered_map>

#include "../Interface/IServer.hpp"

namespace network {

struct ClientInfo {
    asio::ip::udp::endpoint endpoint;
    std::chrono::steady_clock::time_point lastActivity;
    uint32_t sequence = 0;
};

class AsioServer : public IServer {
  public:
    AsioServer();
    ~AsioServer() override;

    bool start(uint16_t port) override;
    void stop() override;
    bool isRunning() const override;

    void send(ClientId client, const Packet &packet) override;
    void broadcast(const Packet &packet) override;
    void broadcastExcept(ClientId excluded, const Packet &packet) override;

    void kick(ClientId client) override;
    bool isClientConnected(ClientId client) const override;
    std::vector<ClientId> getConnectedClients() const override;
    size_t getClientCount() const override;

    void poll() override;

    void onReceive(ReceiveCallback callback) override;
    void onConnect(ConnectCallback callback) override;
    void onDisconnect(DisconnectCallback callback) override;
    void onError(ErrorCallback callback) override;

  protected:
    virtual void onClientConnect(ClientId id);
    virtual void onClientDisconnect(ClientId id);
    virtual void onClientReceive(ClientId id, const Packet &packet);
    virtual void onServerError(const std::string &error);

  private:
    void startReceive();
    void handleReceive(const asio::error_code &error, std::size_t bytes);
    void processReceivedPackets();
    void checkTimeouts();
    ClientId findOrCreateClient(const asio::ip::udp::endpoint &endpoint);
    ClientId generateClientId();
    uint32_t getCurrentTimestamp() const;

    asio::io_context _ioContext;
    std::unique_ptr<asio::ip::udp::socket> _socket;
    asio::ip::udp::endpoint _senderEndpoint;

    std::array<uint8_t, 1024> _receiveBuffer;

    std::unordered_map<ClientId, ClientInfo> _clients;
    std::unordered_map<std::string, ClientId> _endpointToClient;
    mutable std::mutex _clientsMutex;
    ClientId _nextClientId = 1;

    struct ReceivedPacket {
        ClientId clientId;
        Packet packet;
    };
    std::queue<ReceivedPacket> _receivedPackets;
    std::mutex _queueMutex;

    std::vector<ClientId> _pendingConnects;
    std::mutex _connectMutex;

    ReceiveCallback _receiveCallback;
    ConnectCallback _connectCallback;
    DisconnectCallback _disconnectCallback;
    ErrorCallback _errorCallback;

    std::atomic<bool> _running{false};
    std::chrono::steady_clock::time_point _startTime;
    std::chrono::steady_clock::time_point _lastTimeoutCheck;

    static constexpr auto CLIENT_TIMEOUT = std::chrono::seconds(30);
    static constexpr auto TIMEOUT_CHECK_INTERVAL = std::chrono::seconds(5);
};
} // namespace network

#endif