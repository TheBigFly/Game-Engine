#include <cstring>

#include "AsioTcpClient.hpp"

namespace network {

AsioTcpClient::AsioTcpClient() : _socket(_ioContext) {}

AsioTcpClient::~AsioTcpClient() { disconnect(); }

bool AsioTcpClient::connect(const std::string &host, uint16_t port) {
    try {
        asio::ip::tcp::resolver resolver(_ioContext);
        auto endpoints = resolver.resolve(host, std::to_string(port));

        asio::connect(_socket, endpoints);
        _connected = true;

        startReceive();

        onTcpConnect();
        return true;
    } catch (const std::exception &e) {
        onTcpError(std::string("Connection failed: ") + e.what());
        return false;
    }
}

void AsioTcpClient::disconnect() {
    if (_connected) {
        _connected = false;

        if (_socket.is_open()) {
            asio::error_code ec;
            _socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
            _socket.close(ec);
        }

        onTcpDisconnect();
    }
}

bool AsioTcpClient::isConnected() const { return _connected; }

void AsioTcpClient::send(const std::vector<uint8_t> &data) {
    if (!_connected)
        return;

    try {
        uint32_t size = static_cast<uint32_t>(data.size());
        std::vector<uint8_t> buffer(4 + data.size());

        buffer[0] = static_cast<uint8_t>(size & 0xFF);
        buffer[1] = static_cast<uint8_t>((size >> 8) & 0xFF);
        buffer[2] = static_cast<uint8_t>((size >> 16) & 0xFF);
        buffer[3] = static_cast<uint8_t>((size >> 24) & 0xFF);

        std::memcpy(buffer.data() + 4, data.data(), data.size());

        asio::write(_socket, asio::buffer(buffer));
    } catch (const std::exception &e) {
        onTcpError(std::string("Send failed: ") + e.what());
        disconnect();
    }
}

void AsioTcpClient::poll() {
    _ioContext.poll();
    _ioContext.restart();
    processReceivedMessages();
}

void AsioTcpClient::startReceive() {
    if (!_connected || !_socket.is_open())
        return;

    asio::async_read(_socket, asio::buffer(_sizeBuffer),
                     [this](const asio::error_code &error, std::size_t bytes) {
                         if (!_connected)
                             return;

                         if (error) {
                             if (error != asio::error::operation_aborted) {
                                 disconnect();
                             }
                             return;
                         }

                         if (bytes != 4) {
                             startReceive();
                             return;
                         }

                         uint32_t payloadSize = static_cast<uint32_t>(_sizeBuffer[0]) |
                                                (static_cast<uint32_t>(_sizeBuffer[1]) << 8) |
                                                (static_cast<uint32_t>(_sizeBuffer[2]) << 16) |
                                                (static_cast<uint32_t>(_sizeBuffer[3]) << 24);

                         if (payloadSize > 65536) {
                             onTcpError("Received message too large");
                             disconnect();
                             return;
                         }

                         _dataBuffer.resize(payloadSize);
                         asio::async_read(_socket, asio::buffer(_dataBuffer),
                                          [this](const asio::error_code &err, std::size_t) {
                                              if (!_connected)
                                                  return;

                                              if (!err) {
                                                  std::lock_guard<std::mutex> lock(_queueMutex);
                                                  _receivedMessages.push(_dataBuffer);
                                              }

                                              startReceive();
                                          });
                     });
}

void AsioTcpClient::processReceivedMessages() {
    std::lock_guard<std::mutex> lock(_queueMutex);

    while (!_receivedMessages.empty()) {
        onTcpReceive(_receivedMessages.front());
        _receivedMessages.pop();
    }
}

void AsioTcpClient::onTcpConnect() {
    if (_connectCallback)
        _connectCallback();
}

void AsioTcpClient::onTcpDisconnect() {
    if (_disconnectCallback)
        _disconnectCallback();
}

void AsioTcpClient::onTcpReceive(const std::vector<uint8_t> &data) {
    if (_receiveCallback)
        _receiveCallback(data);
}

void AsioTcpClient::onTcpError(const std::string &error) {
    if (_errorCallback)
        _errorCallback(error);
}

void AsioTcpClient::onReceive(ReceiveCallback callback) { _receiveCallback = std::move(callback); }
void AsioTcpClient::onConnect(ConnectCallback callback) { _connectCallback = std::move(callback); }
void AsioTcpClient::onDisconnect(DisconnectCallback callback) {
    _disconnectCallback = std::move(callback);
}
void AsioTcpClient::onError(ErrorCallback callback) { _errorCallback = std::move(callback); }

} // namespace network
