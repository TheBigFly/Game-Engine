#include "AsioClient.hpp"
#include <iostream>

namespace network {

    AsioClient::AsioClient()
        : _startTime(std::chrono::steady_clock::now())
    {
    }

    AsioClient::~AsioClient() {
        disconnect();
    }

    bool AsioClient::connect(const std::string& host, uint16_t port) {
        try {
            std::cout << "[AsioClient] Connecting to " << host << ":" << port << std::endl;

            asio::ip::udp::resolver resolver(_ioContext);
            asio::ip::udp::resolver::query query(
                asio::ip::udp::v4(), host, std::to_string(port)
            );
            auto endpoints = resolver.resolve(query);
            _serverEndpoint = *endpoints.begin();

            std::cout << "[AsioClient] Resolved server endpoint: "
                      << _serverEndpoint.address().to_string() << ":"
                      << _serverEndpoint.port() << std::endl;

            _socket = std::make_unique<asio::ip::udp::socket>(_ioContext);
            _socket->open(asio::ip::udp::v4());

            _socket->bind(asio::ip::udp::endpoint(asio::ip::udp::v4(), 0));

            std::cout << "[AsioClient] Local socket bound to port "
                      << _socket->local_endpoint().port() << std::endl;

            _connected = true;

            Packet connectPacket(PacketType::CONNECT);
            auto buffer = connectPacket.serialize();
            _socket->send_to(asio::buffer(buffer), _serverEndpoint);
            std::cout << "[AsioClient] Sent CONNECT packet to server" << std::endl;

            startReceive();

            if (_connectCallback) {
                _connectCallback();
            }
            return true;
        } catch (const std::exception& e) {
            std::cerr << "[AsioClient] Connection failed: " << e.what() << std::endl;
            if (_errorCallback) {
                _errorCallback(std::string("Connection failed: ") + e.what());
            }
            return false;
        }
    }

    void AsioClient::disconnect() {
        if (_connected) {
            Packet disconnectPacket(PacketType::DISCONNECT);
            disconnectPacket.setClientId(_clientId);

            try {
                if (_socket) {
                    auto buffer = disconnectPacket.serialize();
                    _socket->send_to(asio::buffer(buffer), _serverEndpoint);
                }
            } catch (...) {
            }

            _connected = false;

            if (_socket && _socket->is_open()) {
                asio::error_code ec;
                _socket->close(ec);
            }
            _socket.reset();

            if (_disconnectCallback) {
                _disconnectCallback();
            }
        }
    }

    bool AsioClient::isConnected() const {
        return _connected;
    }

    void AsioClient::send(const Packet& packet) {
        if (!_connected || !_socket) return;

        try {
            Packet mutablePacket = packet;
            mutablePacket.setSequence(_sequence++);
            mutablePacket.setTimestamp(getCurrentTimestamp());
            mutablePacket.setClientId(_clientId);

            auto buffer = mutablePacket.serialize();
            _socket->send_to(asio::buffer(buffer), _serverEndpoint);
        } catch (const std::exception& e) {
            if (_errorCallback) {
                _errorCallback(std::string("Send failed: ") + e.what());
            }
        }
    }

    void AsioClient::poll() {
        _ioContext.poll();
        _ioContext.restart();

        processReceivedPackets();
    }

    void AsioClient::startReceive() {
        if (!_connected || !_socket) return;

        _socket->async_receive_from(
            asio::buffer(_receiveBuffer),
            _senderEndpoint,
            [this](const asio::error_code& error, std::size_t bytes) {
                handleReceive(error, bytes);
            }
        );
    }

    void AsioClient::handleReceive(const asio::error_code& error, std::size_t bytes) {
        if (!_connected || !_socket) return;

        if (!error && bytes > 0) {
            try {
                std::vector<uint8_t> data(_receiveBuffer.begin(),
                                          _receiveBuffer.begin() + bytes);
                Packet packet = Packet::deserialize(data);

                std::cout << "[AsioClient] Received packet type: " << static_cast<int>(packet.getType())
                          << " (" << bytes << " bytes)" << std::endl;

                if (packet.getType() == PacketType::CONNECT_ACK) {
                    _clientId = packet.getClientId();
                    std::cout << "[AsioClient] CONNECT_ACK received! clientId=" << _clientId << std::endl;
                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _receivedPackets.push(std::move(packet));
                } else if (packet.getType() == PacketType::PONG) {
                    uint32_t sentTime;
                    packet >> sentTime;
                    _lastPing = getCurrentTimestamp() - sentTime;
                } else {
                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _receivedPackets.push(std::move(packet));
                }
            } catch (const std::exception& e) {
                std::cerr << "[AsioClient] Invalid packet received: " << e.what() << std::endl;
                if (_errorCallback) {
                    _errorCallback(std::string("Invalid packet: ") + e.what());
                }
            }
        } else if (error) {
            if (error != asio::error::operation_aborted) {
                std::cerr << "[AsioClient] UDP error (code " << error.value() << "): "
                          << error.message() << std::endl;
            }
        }

        if (_connected && _socket) {
            startReceive();
        }
    }

    void AsioClient::processReceivedPackets() {
        std::lock_guard<std::mutex> lock(_queueMutex);

        while (!_receivedPackets.empty()) {
            if (_receiveCallback) {
                _receiveCallback(_receivedPackets.front());
            }
            _receivedPackets.pop();
        }
    }

    uint32_t AsioClient::getCurrentTimestamp() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - _startTime);
        return static_cast<uint32_t>(duration.count());
    }

    void AsioClient::onReceive(ReceiveCallback callback) {
        _receiveCallback = std::move(callback);
    }

    void AsioClient::onConnect(ConnectCallback callback) {
        _connectCallback = std::move(callback);
    }

    void AsioClient::onDisconnect(DisconnectCallback callback) {
        _disconnectCallback = std::move(callback);
    }

    void AsioClient::onError(ErrorCallback callback) {
        _errorCallback = std::move(callback);
    }

    uint32_t AsioClient::getClientId() const {
        return _clientId;
    }

    uint32_t AsioClient::getPing() const {
        return _lastPing;
    }
}
