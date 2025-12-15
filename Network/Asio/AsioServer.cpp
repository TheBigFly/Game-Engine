#include "AsioServer.hpp"
#include <algorithm>
#include <iostream>

namespace network {

    AsioServer::AsioServer()
        : _startTime(std::chrono::steady_clock::now())
        , _lastTimeoutCheck(std::chrono::steady_clock::now())
    {
    }

    AsioServer::~AsioServer() {
        stop();
    }

    bool AsioServer::start(uint16_t port) {
        try {
            _socket = std::make_unique<asio::ip::udp::socket>(
                _ioContext,
                asio::ip::udp::endpoint(asio::ip::udp::v4(), port)
            );

            _running = true;
            startReceive();
            return true;
        } catch (const std::exception& e) {
            if (_errorCallback) {
                _errorCallback(std::string("Server start failed: ") + e.what());
            }
            return false;
        }
    }

    void AsioServer::stop() {
        if (_running) {
            _running = false;

            Packet disconnectPacket(PacketType::DISCONNECT);
            broadcast(disconnectPacket);

            if (_socket && _socket->is_open()) {
                asio::error_code ec;
                _socket->close(ec);
            }
            _socket.reset();

            std::lock_guard<std::mutex> lock(_clientsMutex);
            _clients.clear();
            _endpointToClient.clear();
        }
    }

    bool AsioServer::isRunning() const {
        return _running;
    }

    void AsioServer::send(ClientId client, const Packet& packet) {
        if (!_running) return;

        std::lock_guard<std::mutex> lock(_clientsMutex);
        auto it = _clients.find(client);
        if (it == _clients.end()) return;

        try {
            Packet mutablePacket = packet;
            mutablePacket.setSequence(it->second.sequence++);
            mutablePacket.setTimestamp(getCurrentTimestamp());
            mutablePacket.setClientId(client);

            auto buffer = mutablePacket.serialize();
            _socket->send_to(asio::buffer(buffer), it->second.endpoint);
        } catch (const std::exception& e) {
            if (_errorCallback) {
                _errorCallback(std::string("Send failed: ") + e.what());
            }
        }
    }

    void AsioServer::broadcast(const Packet& packet) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        for (const auto& [clientId, info] : _clients) {
            try {
                Packet mutablePacket = packet;
                mutablePacket.setTimestamp(getCurrentTimestamp());
                mutablePacket.setClientId(clientId);

                auto buffer = mutablePacket.serialize();
                _socket->send_to(asio::buffer(buffer), info.endpoint);
            } catch (...) {
            }
        }
    }

    void AsioServer::broadcastExcept(ClientId excluded, const Packet& packet) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        for (const auto& [clientId, info] : _clients) {
            if (clientId == excluded) continue;

            try {
                Packet mutablePacket = packet;
                mutablePacket.setTimestamp(getCurrentTimestamp());
                mutablePacket.setClientId(clientId);

                auto buffer = mutablePacket.serialize();
                _socket->send_to(asio::buffer(buffer), info.endpoint);
            } catch (...) {
            }
        }
    }

    void AsioServer::kick(ClientId client) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        auto it = _clients.find(client);
        if (it == _clients.end()) return;

        try {
            Packet kickPacket(PacketType::DISCONNECT);
            kickPacket.setClientId(client);
            auto buffer = kickPacket.serialize();
            _socket->send_to(asio::buffer(buffer), it->second.endpoint);
        } catch (...) {}

        std::string endpointKey = it->second.endpoint.address().to_string()
                                + ":" + std::to_string(it->second.endpoint.port());
        _endpointToClient.erase(endpointKey);
        _clients.erase(it);

        if (_disconnectCallback) {
            _disconnectCallback(client);
        }
    }

    bool AsioServer::isClientConnected(ClientId client) const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        return _clients.find(client) != _clients.end();
    }

    std::vector<ClientId> AsioServer::getConnectedClients() const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        std::vector<ClientId> clients;
        clients.reserve(_clients.size());
        for (const auto& [id, info] : _clients) {
            clients.push_back(id);
        }
        return clients;
    }

    size_t AsioServer::getClientCount() const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        return _clients.size();
    }

    void AsioServer::poll() {
        size_t handlers = _ioContext.poll();
        _ioContext.restart();

        processReceivedPackets();
        checkTimeouts();
    }

    void AsioServer::startReceive() {
        if (!_running || !_socket) {
            return;
        }

        _socket->async_receive_from(
            asio::buffer(_receiveBuffer),
            _senderEndpoint,
            [this](const asio::error_code& error, std::size_t bytes) {
                handleReceive(error, bytes);
            }
        );
    }

    void AsioServer::handleReceive(const asio::error_code& error, std::size_t bytes) {
        if (!_running) return;

        if (!error && bytes > 0) {
            try {
                std::vector<uint8_t> data(_receiveBuffer.begin(),
                                          _receiveBuffer.begin() + bytes);
                Packet packet = Packet::deserialize(data);

                ClientId clientId = findOrCreateClient(_senderEndpoint);

                {
                    std::lock_guard<std::mutex> lock(_clientsMutex);
                    if (_clients.count(clientId)) {
                        _clients[clientId].lastActivity = std::chrono::steady_clock::now();
                    }
                }

                if (packet.getType() == PacketType::CONNECT) {
                    Packet ack(PacketType::CONNECT_ACK);
                    ack.setClientId(clientId);
                    send(clientId, ack);
                } else if (packet.getType() == PacketType::PING) {
                    Packet pong(PacketType::PONG);
                    pong << packet.getTimestamp();
                    send(clientId, pong);
                } else if (packet.getType() == PacketType::DISCONNECT) {
                    kick(clientId);
                } else {
                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _receivedPackets.push({clientId, std::move(packet)});
                }
            } catch (const std::exception& e) {
                if (_errorCallback) {
                    _errorCallback(std::string("Invalid packet: ") + e.what());
                }
            }
        } else if (error) {
            if (_errorCallback) {
                _errorCallback(std::string("Receive error: ") + error.message());
            }
        }

        startReceive();
    }

    void AsioServer::processReceivedPackets() {
        // Process pending connects first (so they can receive packets)
        {
            std::lock_guard<std::mutex> lock(_connectMutex);
            for (ClientId clientId : _pendingConnects) {
                if (_connectCallback) {
                    _connectCallback(clientId);
                }
            }
            _pendingConnects.clear();
        }

        // Process received packets
        std::lock_guard<std::mutex> lock(_queueMutex);
        while (!_receivedPackets.empty()) {
            if (_receiveCallback) {
                auto& rp = _receivedPackets.front();
                _receiveCallback(rp.clientId, rp.packet);
            }
            _receivedPackets.pop();
        }
    }

    void AsioServer::checkTimeouts() {
        auto now = std::chrono::steady_clock::now();
        if (now - _lastTimeoutCheck < TIMEOUT_CHECK_INTERVAL) return;
        _lastTimeoutCheck = now;

        std::vector<ClientId> toRemove;

        {
            std::lock_guard<std::mutex> lock(_clientsMutex);
            for (const auto& [id, info] : _clients) {
                if (now - info.lastActivity > CLIENT_TIMEOUT) {
                    toRemove.push_back(id);
                }
            }
        }

        for (ClientId id : toRemove) {
            kick(id);
        }
    }

    ClientId AsioServer::findOrCreateClient(const asio::ip::udp::endpoint& endpoint) {
        std::string key = endpoint.address().to_string()
                        + ":" + std::to_string(endpoint.port());

        std::lock_guard<std::mutex> lock(_clientsMutex);

        auto it = _endpointToClient.find(key);
        if (it != _endpointToClient.end()) {
            return it->second;
        }

        ClientId newId = generateClientId();
        ClientInfo info;
        info.endpoint = endpoint;
        info.lastActivity = std::chrono::steady_clock::now();

        _clients[newId] = info;
        _endpointToClient[key] = newId;

        // Queue the connect callback to be called from poll() thread, not async handler thread
        {
            std::lock_guard<std::mutex> lock(_connectMutex);
            _pendingConnects.push_back(newId);
            std::cout << "[AsioServer] Queued connectCallback for clientId=" << newId << std::endl;
        }

        return newId;
    }

    ClientId AsioServer::generateClientId() {
        return _nextClientId++;
    }

    uint32_t AsioServer::getCurrentTimestamp() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - _startTime);
        return static_cast<uint32_t>(duration.count());
    }

    void AsioServer::onReceive(ReceiveCallback callback) {
        _receiveCallback = std::move(callback);
    }

    void AsioServer::onConnect(ConnectCallback callback) {
        _connectCallback = std::move(callback);
    }

    void AsioServer::onDisconnect(DisconnectCallback callback) {
        _disconnectCallback = std::move(callback);
    }

    void AsioServer::onError(ErrorCallback callback) {
        _errorCallback = std::move(callback);
    }
}