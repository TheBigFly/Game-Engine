#ifndef ASIO_CLIENT_HPP
#define ASIO_CLIENT_HPP

#include <asio.hpp>
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <queue>

#include "../Interface/IClient.hpp"

namespace network {

class AsioClient : public IClient {
  public:
    AsioClient();
    ~AsioClient() override;

    bool connect(const std::string &host, uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;

    void send(const Packet &packet) override;
    void poll() override;

    void onReceive(ReceiveCallback callback) override;
    void onConnect(ConnectCallback callback) override;
    void onDisconnect(DisconnectCallback callback) override;
    void onError(ErrorCallback callback) override;

    uint32_t getClientId() const override;
    uint32_t getPing() const override;

  protected:
    virtual void onUdpConnect();
    virtual void onUdpDisconnect();
    virtual void onUdpReceive(const Packet &packet);
    virtual void onUdpError(const std::string &error);

  private:
    void startReceive();
    void handleReceive(const asio::error_code &error, std::size_t bytes);
    void processReceivedPackets();
    uint32_t getCurrentTimestamp() const;

    asio::io_context _ioContext;
    std::unique_ptr<asio::ip::udp::socket> _socket;
    asio::ip::udp::endpoint _serverEndpoint;
    asio::ip::udp::endpoint _senderEndpoint;

    std::array<uint8_t, 1024> _receiveBuffer;

    std::queue<Packet> _receivedPackets;
    std::mutex _queueMutex;

    ReceiveCallback _receiveCallback;
    ConnectCallback _connectCallback;
    DisconnectCallback _disconnectCallback;
    ErrorCallback _errorCallback;

    std::atomic<bool> _connected{false};
    uint32_t _clientId = 0;
    uint32_t _sequence = 0;
    uint32_t _lastPing = 0;

    std::chrono::steady_clock::time_point _startTime;
};
} // namespace network

#endif