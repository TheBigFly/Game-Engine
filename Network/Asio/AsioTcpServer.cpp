#include "AsioTcpServer.hpp"
#include <cstring>

namespace network {

    AsioTcpServer::AsioTcpServer() = default;

    AsioTcpServer::~AsioTcpServer() {
        stop();
    }

    bool AsioTcpServer::start(uint16_t port) {
        try {
            _acceptor = std::make_unique<asio::ip::tcp::acceptor>(
                _ioContext,
                asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port)
            );

            _running = true;
            startAccept();
            return true;
        } catch (const std::exception& e) {
            if (_errorCallback) {
                _errorCallback(std::string("Server start failed: ") + e.what());
            }
            return false;
        }
    }

    void AsioTcpServer::stop() {
        if (_running) {
            _running = false;

            if (_acceptor) {
                asio::error_code ec;
                _acceptor->close(ec);
            }

            std::lock_guard<std::mutex> lock(_clientsMutex);
            for (auto& [id, session] : _clients) {
                if (session->socket.is_open()) {
                    asio::error_code ec;
                    session->socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
                    session->socket.close(ec);
                }
            }
            _clients.clear();
        }
    }

    bool AsioTcpServer::isRunning() const {
        return _running;
    }

    void AsioTcpServer::sendToClient(std::shared_ptr<ClientSession> session,
                                      const std::vector<uint8_t>& data) {
        if (!session->connected) return;

        try {
            uint32_t size = static_cast<uint32_t>(data.size());
            std::vector<uint8_t> buffer(4 + data.size());

            buffer[0] = static_cast<uint8_t>(size & 0xFF);
            buffer[1] = static_cast<uint8_t>((size >> 8) & 0xFF);
            buffer[2] = static_cast<uint8_t>((size >> 16) & 0xFF);
            buffer[3] = static_cast<uint8_t>((size >> 24) & 0xFF);

            std::memcpy(buffer.data() + 4, data.data(), data.size());

            asio::write(session->socket, asio::buffer(buffer));
        } catch (...) {
            std::lock_guard<std::mutex> lock(_disconnectMutex);
            _pendingDisconnects.push_back(session->id);
        }
    }

    void AsioTcpServer::send(TcpClientId client, const std::vector<uint8_t>& data) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        auto it = _clients.find(client);
        if (it != _clients.end() && it->second->connected) {
            sendToClient(it->second, data);
        }
    }

    void AsioTcpServer::broadcast(const std::vector<uint8_t>& data) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        for (auto& [id, session] : _clients) {
            if (session->connected) {
                sendToClient(session, data);
            }
        }
    }

    void AsioTcpServer::broadcastExcept(TcpClientId excluded, const std::vector<uint8_t>& data) {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        for (auto& [id, session] : _clients) {
            if (id != excluded && session->connected) {
                sendToClient(session, data);
            }
        }
    }

    void AsioTcpServer::kick(TcpClientId client) {
        removeClient(client);
    }

    bool AsioTcpServer::isClientConnected(TcpClientId client) const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        auto it = _clients.find(client);
        return it != _clients.end() && it->second->connected;
    }

    std::vector<TcpClientId> AsioTcpServer::getConnectedClients() const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        std::vector<TcpClientId> clients;
        clients.reserve(_clients.size());
        for (const auto& [id, session] : _clients) {
            if (session->connected) {
                clients.push_back(id);
            }
        }
        return clients;
    }

    size_t AsioTcpServer::getClientCount() const {
        std::lock_guard<std::mutex> lock(_clientsMutex);
        return _clients.size();
    }

    void AsioTcpServer::poll() {
        _ioContext.poll();
        _ioContext.restart();

        processPendingDisconnects();
        processReceivedMessages();
    }

    void AsioTcpServer::startAccept() {
        if (!_running) return;

        auto session = std::make_shared<ClientSession>(_ioContext, _nextClientId++);

        _acceptor->async_accept(
            session->socket,
            [this, session](const asio::error_code& error) {
                if (!_running) return;

                if (!error) {
                    {
                        std::lock_guard<std::mutex> lock(_clientsMutex);
                        _clients[session->id] = session;
                    }

                    if (_connectCallback) {
                        _connectCallback(session->id);
                    }

                    startReceive(session);
                } else if (_errorCallback) {
                    _errorCallback(std::string("Accept error: ") + error.message());
                }

                startAccept();
            }
        );
    }

    void AsioTcpServer::startReceive(std::shared_ptr<ClientSession> session) {
        if (!_running || !session->connected) return;

        asio::async_read(
            session->socket,
            asio::buffer(session->sizeBuffer),
            [this, session](const asio::error_code& error, std::size_t bytes) {
                if (!_running || !session->connected) return;

                if (error) {
                    if (error != asio::error::operation_aborted) {
                        std::lock_guard<std::mutex> lock(_disconnectMutex);
                        _pendingDisconnects.push_back(session->id);
                    }
                    return;
                }

                if (bytes != 4) {
                    startReceive(session);
                    return;
                }

                uint32_t payloadSize =
                    static_cast<uint32_t>(session->sizeBuffer[0]) |
                    (static_cast<uint32_t>(session->sizeBuffer[1]) << 8) |
                    (static_cast<uint32_t>(session->sizeBuffer[2]) << 16) |
                    (static_cast<uint32_t>(session->sizeBuffer[3]) << 24);

                if (payloadSize > 65536) {
                    std::lock_guard<std::mutex> lock(_disconnectMutex);
                    _pendingDisconnects.push_back(session->id);
                    return;
                }

                session->dataBuffer.resize(payloadSize);
                asio::async_read(
                    session->socket,
                    asio::buffer(session->dataBuffer),
                    [this, session](const asio::error_code& err, std::size_t) {
                        if (!_running || !session->connected) return;

                        if (!err) {
                            std::lock_guard<std::mutex> lock(_queueMutex);
                            _receivedMessages.push({session->id, session->dataBuffer});
                        }

                        startReceive(session);
                    }
                );
            }
        );
    }

    void AsioTcpServer::processPendingDisconnects() {
        std::vector<TcpClientId> toDisconnect;
        {
            std::lock_guard<std::mutex> lock(_disconnectMutex);
            toDisconnect = std::move(_pendingDisconnects);
            _pendingDisconnects.clear();
        }

        for (TcpClientId id : toDisconnect) {
            removeClient(id);
        }
    }

    void AsioTcpServer::processReceivedMessages() {
        std::lock_guard<std::mutex> lock(_queueMutex);

        while (!_receivedMessages.empty()) {
            if (_receiveCallback) {
                auto& msg = _receivedMessages.front();
                _receiveCallback(msg.clientId, msg.data);
            }
            _receivedMessages.pop();
        }
    }

    void AsioTcpServer::removeClient(TcpClientId clientId) {
        std::shared_ptr<ClientSession> session;

        {
            std::lock_guard<std::mutex> lock(_clientsMutex);
            auto it = _clients.find(clientId);
            if (it == _clients.end()) return;

            session = it->second;
            session->connected = false;

            if (session->socket.is_open()) {
                asio::error_code ec;
                session->socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
                session->socket.close(ec);
            }

            _clients.erase(it);
        }

        if (_disconnectCallback) {
            _disconnectCallback(clientId);
        }
    }

    void AsioTcpServer::onReceive(ReceiveCallback callback) {
        _receiveCallback = std::move(callback);
    }

    void AsioTcpServer::onConnect(ConnectCallback callback) {
        _connectCallback = std::move(callback);
    }

    void AsioTcpServer::onDisconnect(DisconnectCallback callback) {
        _disconnectCallback = std::move(callback);
    }

    void AsioTcpServer::onError(ErrorCallback callback) {
        _errorCallback = std::move(callback);
    }

}