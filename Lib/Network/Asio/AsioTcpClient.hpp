#ifndef ASIO_TCP_CLIENT_HPP
#define ASIO_TCP_CLIENT_HPP

#include <array>
#include <asio.hpp>
#include <atomic>
#include <mutex>
#include <queue>

#include "../Interface/ITcpClient.hpp"


namespace network {

class AsioTcpClient : public ITcpClient {
  public:
    AsioTcpClient();
    ~AsioTcpClient() override;

    bool connect(const std::string &host, uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;

    void send(const std::vector<uint8_t> &data) override;
    void poll() override;

    void onReceive(ReceiveCallback callback) override;
    void onConnect(ConnectCallback callback) override;
    void onDisconnect(DisconnectCallback callback) override;
    void onError(ErrorCallback callback) override;

  protected:
    virtual void onTcpConnect();
    virtual void onTcpDisconnect();
    virtual void onTcpReceive(const std::vector<uint8_t> &data);
    virtual void onTcpError(const std::string &error);

  private:
    void startReceive();
    void processReceivedMessages();

    asio::io_context _ioContext;
    asio::ip::tcp::socket _socket;

    std::array<uint8_t, 4> _sizeBuffer;
    std::vector<uint8_t> _dataBuffer;

    std::queue<std::vector<uint8_t>> _receivedMessages;
    std::mutex _queueMutex;

    ReceiveCallback _receiveCallback;
    ConnectCallback _connectCallback;
    DisconnectCallback _disconnectCallback;
    ErrorCallback _errorCallback;

    std::atomic<bool> _connected{false};
};

} // namespace network

#endif