#include "LobbyClient.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include <iostream>

LobbyClient::LobbyClient(network::INetworkFactory &factory)
    : _tcpClient(factory.createTcpClient()) {
    if (!_tcpClient) {
        throw std::runtime_error("Failed to create TCP client from factory");
    }

    _tcpClient->onReceive(
        [this](const std::vector<uint8_t> &data) { handleIncomingMessage(data); });

    _tcpClient->onConnect([this]() { onConnected(); });

    _tcpClient->onDisconnect([this]() { onDisconnected(); });

    _tcpClient->onError([this](const std::string &error) { onError(error); });
}

LobbyClient::~LobbyClient() {
    if (_connected) {
        disconnect();
    }
}

bool LobbyClient::connect(const std::string &host, uint16_t port) {
    if (!_tcpClient->connect(host, port)) {
        return false;
    }

    update();

    if (_connected) {
        auto payload = network::lobby::ProtocolBuilder::connect();
        _tcpClient->send(payload.data);
        std::cout << "[LobbyClient] Sent CONNECT command" << std::endl;
    }

    return _connected;
}

void LobbyClient::disconnect() {
    if (_tcpClient) {
        _tcpClient->disconnect();
    }
    _connected = false;
    _currentLobby.reset();
    _lobbies.clear();
}

bool LobbyClient::isConnected() const {
    return _connected && _tcpClient && _tcpClient->isConnected();
}

void LobbyClient::createLobby(const std::string &playerName) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected, cannot create lobby" << std::endl;
        return;
    }

    _playerName = playerName;

    auto payload = network::lobby::ProtocolBuilder::createLobby();
    _tcpClient->send(payload.data);
    std::cout << "[LobbyClient] Sent CREATE_LOBBY command" << std::endl;
}

void LobbyClient::joinLobby(uint8_t lobbyId, const std::string &playerName) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected, cannot join lobby" << std::endl;
        return;
    }

    _playerName = playerName;
    _pendingJoinLobbyId = lobbyId;

    auto payload = network::lobby::ProtocolBuilder::joinLobby(lobbyId, playerName);
    _tcpClient->send(payload.data);
    std::cout << "[LobbyClient] Sent JOIN_LOBBY command for lobby " << (int)lobbyId << std::endl;
}

void LobbyClient::leaveLobby(uint8_t lobbyId) {
    if (!isConnected()) {
        return;
    }

    auto payload = network::lobby::ProtocolBuilder::leaveLobby(lobbyId);
    _tcpClient->send(payload.data);
    std::cout << "[LobbyClient] Sent LEAVE_LOBBY command for lobby " << (int)lobbyId << std::endl;

    _currentLobby.reset();
}

void LobbyClient::launchGame(uint8_t lobbyId) {
    if (!isConnected()) {
        return;
    }

    auto payload = network::lobby::ProtocolBuilder::launchGame(lobbyId);
    _tcpClient->send(payload.data);
    std::cout << "[LobbyClient] Sent LAUNCH_GAME command for lobby " << (int)lobbyId << std::endl;
}

const std::vector<network::lobby::LobbyData> &LobbyClient::getLobbies() const { return _lobbies; }

const network::lobby::LobbyData *LobbyClient::getCurrentLobby() const {
    if (_currentLobby.has_value()) {
        return &_currentLobby.value();
    }
    return nullptr;
}

void LobbyClient::onLobbyJoined(LobbyJoinedCallback callback) { _lobbyJoinedCallback = callback; }

void LobbyClient::onGameStart(GameStartCallback callback) { _gameStartCallback = callback; }

void LobbyClient::onLobbyList(LobbyListCallback callback) { _lobbyListCallback = callback; }

void LobbyClient::update() {
    if (_tcpClient) {
        _tcpClient->poll();
    }
}

// ITcpClient interface implementation
void LobbyClient::send(const std::vector<uint8_t> &data) {
    if (_tcpClient) {
        _tcpClient->send(data);
    }
}

void LobbyClient::poll() {
    if (_tcpClient) {
        _tcpClient->poll();
    }
}

void LobbyClient::onReceive(ReceiveCallback callback) {
    _externalReceiveCallback = callback;
}

void LobbyClient::onConnect(ConnectCallback callback) {
    _externalConnectCallback = callback;
}

void LobbyClient::onDisconnect(DisconnectCallback callback) {
    _externalDisconnectCallback = callback;
}

void LobbyClient::onError(ErrorCallback callback) {
    _externalErrorCallback = callback;
}

void LobbyClient::handleIncomingMessage(const std::vector<uint8_t> &data) {
    // Propagate to external callback if set
    if (_externalReceiveCallback) {
        _externalReceiveCallback(data);
    }

    try {
        network::lobby::Payload payload(data);
        auto command = payload.getCommand();

        std::cout << "[LobbyClient] Received command: " << static_cast<int>(command) << std::endl;

        switch (command) {
            case network::lobby::CommandType::CONNECT: {
                bool ok = network::lobby::ProtocolReader::readConnectResponse(payload);
                if (ok) {
                    std::cout << "[LobbyClient] Connection acknowledged by server" << std::endl;
                    _connected = true;
                } else {
                    std::cerr << "[LobbyClient] Connection rejected by server" << std::endl;
                    _connected = false;
                }
                break;
            }

            case network::lobby::CommandType::LOBBY_LIST: {
                _lobbies = network::lobby::ProtocolReader::readLobbyList(payload);
                std::cout << "[LobbyClient] Received " << _lobbies.size() << " lobbies"
                          << std::endl;

                if (_waitingForJoinUpdate && _pendingJoinLobbyId != 0) {
                    _waitingForJoinUpdate = false;

                    for (const auto &lobby : _lobbies) {
                        if (lobby.id == _pendingJoinLobbyId) {
                            bool found = false;
                            for (int i = 0; i < 4; i++) {
                                if (std::string(lobby.playerNames[i]) == _playerName) {
                                    found = true;
                                    break;
                                }
                            }

                            if (found) {
                                _currentLobby = lobby;
                                _pendingJoinLobbyId = 0;
                                std::cout << "[LobbyClient] Successfully joined lobby ID: "
                                          << (int)lobby.id << std::endl;

                                if (_lobbyJoinedCallback) {
                                    _lobbyJoinedCallback(lobby);
                                }
                            }
                            break;
                        }
                    }
                }

                if (_currentLobby.has_value()) {
                    for (const auto &lobby : _lobbies) {
                        if (lobby.id == _currentLobby->id) {
                            _currentLobby = lobby;
                            break;
                        }
                    }
                }

                if (_lobbyListCallback) {
                    _lobbyListCallback(_lobbies);
                }
                break;
            }

            case network::lobby::CommandType::CREATE_LOBBY: {
                auto [ok, lobbyData] =
                    network::lobby::ProtocolReader::readCreateLobbyResponse(payload);
                if (ok) {
                    std::cout << "[LobbyClient] Lobby created successfully, ID: "
                              << (int)lobbyData.id << std::endl;

                    std::cout << "[LobbyClient] Auto-joining created lobby with player name: "
                              << _playerName << std::endl;
                    joinLobby(lobbyData.id, _playerName);
                } else {
                    std::cerr << "[LobbyClient] Failed to create lobby" << std::endl;
                }
                break;
            }

            case network::lobby::CommandType::JOIN_LOBBY: {
                bool ok = network::lobby::ProtocolReader::readJoinLobbyResponse(payload);
                if (ok) {
                    std::cout << "[LobbyClient] Successfully joined lobby" << std::endl;
                    _waitingForJoinUpdate = true;
                } else {
                    std::cerr << "[LobbyClient] Failed to join lobby" << std::endl;
                }
                break;
            }

            case network::lobby::CommandType::GAME_START: {
                uint16_t udpPort = network::lobby::ProtocolReader::readGameStart(payload);
                std::cout << "[LobbyClient] Game starting on UDP port " << udpPort << std::endl;

                if (_gameStartCallback) {
                    _gameStartCallback(udpPort);
                }
                break;
            }

            case network::lobby::CommandType::GAME_END: {
                auto result = network::lobby::ProtocolReader::readGameEnd(payload);
                std::cout << "[LobbyClient] Game ended with result: "
                          << (result == network::lobby::GameResult::VICTORY ? "VICTORY" : "DEFEAT")
                          << std::endl;
                break;
            }

            case network::lobby::CommandType::LEAVE_LOBBY: {
                bool ok = network::lobby::ProtocolReader::readLeaveLobbyResponse(payload);
                if (ok) {
                    std::cout << "[LobbyClient] Successfully left lobby" << std::endl;
                    _currentLobby.reset();
                } else {
                    std::cerr << "[LobbyClient] Failed to leave lobby" << std::endl;
                }
                break;
            }

            default:
                std::cerr << "[LobbyClient] Unknown command type: " << static_cast<int>(command)
                          << std::endl;
                break;
        }
    } catch (const std::exception &e) {
        std::cerr << "[LobbyClient] Error handling message: " << e.what() << std::endl;
    }
}

void LobbyClient::onConnected() {
    std::cout << "[LobbyClient] TCP connection established" << std::endl;
    _connected = true;
    if (_externalConnectCallback) {
        _externalConnectCallback();
    }
}

void LobbyClient::onDisconnected() {
    std::cout << "[LobbyClient] TCP connection closed" << std::endl;
    _connected = false;
    _currentLobby.reset();
    if (_externalDisconnectCallback) {
        _externalDisconnectCallback();
    }
}

void LobbyClient::onError(const std::string &error) {
    std::cerr << "[LobbyClient] Network error: " << error << std::endl;
    if (_externalErrorCallback) {
        _externalErrorCallback(error);
    }
}
