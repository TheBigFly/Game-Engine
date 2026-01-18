#include "LobbyClient.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include <iostream>

LobbyClient::LobbyClient(network::INetworkFactory &factory) {}

LobbyClient::~LobbyClient() {
    if (isConnected()) {
        disconnect();
    }
}

bool LobbyClient::connect(const std::string &host, uint16_t port) {
    if (!network::AsioTcpClient::connect(host, port)) {
        return false;
    }
    update();
    return isConnected();
}

void LobbyClient::update() { this->poll(); }

void LobbyClient::createLobby(const std::string &playerName, network::lobby::GameMode mode,
                              const std::string &lobbyName) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected, cannot create lobby" << std::endl;
        return;
    }
    _playerName = playerName;
    _pendingGameMode = mode;
    auto payload = network::lobby::ProtocolBuilder::createLobby(mode, lobbyName);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent CREATE_LOBBY command with mode "
              << (mode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL")
              << " name: " << lobbyName << std::endl;
}

void LobbyClient::joinLobby(uint8_t lobbyId, const std::string &playerName) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected, cannot join lobby" << std::endl;
        return;
    }
    _playerName = playerName;
    _pendingJoinLobbyId = lobbyId;
    auto payload = network::lobby::ProtocolBuilder::joinLobby(lobbyId, playerName);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent JOIN_LOBBY command for lobby " << (int)lobbyId << std::endl;
}

void LobbyClient::leaveLobby(uint8_t lobbyId) {
    if (!isConnected())
        return;
    auto payload = network::lobby::ProtocolBuilder::leaveLobby(lobbyId);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent LEAVE_LOBBY command for lobby " << (int)lobbyId << std::endl;
    _currentLobby.reset();
}

void LobbyClient::deleteLobby(uint8_t lobbyId) {
    if (!isConnected())
        return;

    auto payload = network::lobby::ProtocolBuilder::deleteLobby(lobbyId);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent DELETE_LOBBY command for lobby " << (int)lobbyId << std::endl;
}

void LobbyClient::launchGame(uint8_t lobbyId, uint8_t levelId) {
    if (!isConnected())
        return;
    auto payload = network::lobby::ProtocolBuilder::launchGame(lobbyId, levelId);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent LAUNCH_GAME command for lobby " << (int)lobbyId << " level "
              << (int)levelId << std::endl;
}

void LobbyClient::sendChat(const std::string &message) {
    if (!isConnected())
        return;
    auto payload = network::lobby::ProtocolBuilder::sendChat(message);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent LOBBY_CHAT command" << std::endl;
}

void LobbyClient::changeMode(uint8_t lobbyId, network::lobby::GameMode mode) {
    if (!isConnected())
        return;
    auto payload = network::lobby::ProtocolBuilder::changeMode(lobbyId, mode);
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent CHANGE_MODE command: "
              << (mode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL") << std::endl;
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
void LobbyClient::onLobbyDeleted(LobbyDeletedCallback callback) {
    _lobbyDeletedCallback = callback;
}

void LobbyClient::onLobbyChat(LobbyChatCallback callback) { _lobbyChatCallback = callback; }

void LobbyClient::onTcpConnect() {
    std::cout << "[LobbyClient] TCP connection established" << std::endl;
    auto payload = network::lobby::ProtocolBuilder::connect();
    this->send(payload.data);
    std::cout << "[LobbyClient] Sent CONNECT command" << std::endl;
}

void LobbyClient::onTcpDisconnect() {
    std::cout << "[LobbyClient] TCP connection closed" << std::endl;
    _currentLobby.reset();
    _lobbies.clear();
}

void LobbyClient::onTcpError(const std::string &error) {
    std::cerr << "[LobbyClient] Network error: " << error << std::endl;
}

void LobbyClient::onTcpReceive(const std::vector<uint8_t> &data) { handleIncomingMessage(data); }

void LobbyClient::handleIncomingMessage(const std::vector<uint8_t> &data) {
    try {
        network::lobby::Payload payload(data);
        auto command = payload.getCommand();

        std::cout << "[LobbyClient] Received command: " << static_cast<int>(command) << std::endl;

        switch (command) {
            case network::lobby::CommandType::CONNECT:
                handleConnectResponse(payload);
                break;
            case network::lobby::CommandType::LOBBY_LIST:
                handleLobbyList(payload);
                break;
            case network::lobby::CommandType::CREATE_LOBBY:
                handleCreateLobbyResponse(payload);
                break;
            case network::lobby::CommandType::JOIN_LOBBY:
                handleJoinLobbyResponse(payload);
                break;
            case network::lobby::CommandType::GAME_START:
                handleGameStart(payload);
                break;
            case network::lobby::CommandType::GAME_END:
                handleGameEnd(payload);
                break;
            case network::lobby::CommandType::LEAVE_LOBBY:
                handleLeaveLobbyResponse(payload);
                break;
            case network::lobby::CommandType::DELETE_LOBBY:
                handleDeleteLobbyResponse(payload);
                break;
            case network::lobby::CommandType::LOBBY_CHAT:
                handleLobbyChat(payload);
                break;
            case network::lobby::CommandType::CHANGE_MODE:
                handleChangeModeResponse(payload);
                break;
            default:
                std::cerr << "[LobbyClient] Unknown command type: " << static_cast<int>(command)
                          << std::endl;
                break;
        }
    } catch (const std::exception &e) {
        std::cerr << "[LobbyClient] Error handling message: " << e.what() << std::endl;
    }
}

void LobbyClient::handleConnectResponse(network::lobby::Payload &payload) {
    bool ok = network::lobby::ProtocolReader::readConnectResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Connection acknowledged by server" << std::endl;
    } else {
        std::cerr << "[LobbyClient] Connection rejected by server" << std::endl;
        disconnect();
    }
}

void LobbyClient::handleLobbyList(network::lobby::Payload &payload) {
    _lobbies = network::lobby::ProtocolReader::readLobbyList(payload);
    std::cout << "[LobbyClient] Received " << _lobbies.size() << " lobbies" << std::endl;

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
                    std::cout << "[LobbyClient] Successfully joined lobby ID: " << (int)lobby.id
                              << std::endl;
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
}

void LobbyClient::handleCreateLobbyResponse(network::lobby::Payload &payload) {
    auto [ok, lobbyData] = network::lobby::ProtocolReader::readCreateLobbyResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Lobby created successfully, ID: " << (int)lobbyData.id
                  << std::endl;
        std::cout << "[LobbyClient] Auto-joining created lobby with player name: " << _playerName
                  << std::endl;
        joinLobby(lobbyData.id, _playerName);
    } else {
        std::cerr << "[LobbyClient] Failed to create lobby" << std::endl;
    }
}

void LobbyClient::handleJoinLobbyResponse(network::lobby::Payload &payload) {
    bool ok = network::lobby::ProtocolReader::readJoinLobbyResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Successfully joined lobby" << std::endl;
        _waitingForJoinUpdate = true;
    } else {
        std::cerr << "[LobbyClient] Failed to join lobby" << std::endl;
    }
}

void LobbyClient::handleGameStart(network::lobby::Payload &payload) {
    auto gameData = network::lobby::ProtocolReader::readGameStart(payload);
    std::cout << "[LobbyClient] Game starting on UDP port " << gameData.udpPort << " with level "
              << (int)gameData.levelId << std::endl;
    if (_gameStartCallback) {
        _gameStartCallback(gameData.udpPort, gameData.levelId);
    }
}

void LobbyClient::handleGameEnd(network::lobby::Payload &payload) {
    auto result = network::lobby::ProtocolReader::readGameEnd(payload);
    std::cout << "[LobbyClient] Game ended with result: "
              << (result == network::lobby::GameResult::VICTORY ? "VICTORY" : "DEFEAT")
              << std::endl;
}

void LobbyClient::handleLeaveLobbyResponse(network::lobby::Payload &payload) {
    bool ok = network::lobby::ProtocolReader::readLeaveLobbyResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Successfully left lobby" << std::endl;
        _currentLobby.reset();
    } else {
        std::cerr << "[LobbyClient] Failed to leave lobby" << std::endl;
    }
}

void LobbyClient::handleDeleteLobbyResponse(network::lobby::Payload &payload) {
    bool ok = network::lobby::ProtocolReader::readDeleteLobbyResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Lobby deleted successfully" << std::endl;
        _currentLobby.reset();

        if (_lobbyDeletedCallback) {
            _lobbyDeletedCallback();
        }
    } else {
        std::cerr << "[LobbyClient] Failed to delete lobby" << std::endl;
    }
}

void LobbyClient::handleLobbyChat(network::lobby::Payload &payload) {
    auto [name, msg] = network::lobby::ProtocolReader::readChatBroadcast(payload);
    std::cout << "[LobbyClient] Chat Received - " << name << ": " << msg << std::endl;
    if (_lobbyChatCallback) {
        _lobbyChatCallback(name, msg);
    }
}

void LobbyClient::handleChangeModeResponse(network::lobby::Payload &payload) {
    bool ok = network::lobby::ProtocolReader::readChangeModeResponse(payload);
    if (ok) {
        std::cout << "[LobbyClient] Game mode changed successfully" << std::endl;
    } else {
        std::cerr << "[LobbyClient] Failed to change game mode" << std::endl;
    }
}
