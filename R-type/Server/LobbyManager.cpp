#include <chrono>
#include <cstring>
#include <future>
#include <thread>

#include "LobbyManager.hpp"
#include "RTypeServer.hpp"

namespace server {

LobbyManager::LobbyManager() {}

bool LobbyManager::start(uint16_t port) {
    onReceive([this](network::TcpClientId id, const std::vector<uint8_t> &data) {
        this->handleMessages(id, data);
    });
    onConnect([this](network::TcpClientId id) { this->handleConnect(id); });

    onDisconnect([this](network::TcpClientId id) { this->handleDisconnect(id); });

    return network::AsioTcpServer::start(port);
}

void LobbyManager::handleConnect(network::TcpClientId clientId) {
    std::cout << "[LobbyManager] Client " << clientId << " connected." << std::endl;
}

void LobbyManager::handleDisconnect(network::TcpClientId clientId) {
    std::cout << "[LobbyManager] Client " << clientId << " disconnected." << std::endl;
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    removePlayerFromLobby(clientId);
}

void LobbyManager::handleMessages(network::TcpClientId clientId, const std::vector<uint8_t> &data) {
    try {
        network::lobby::Payload payload(data);
        network::lobby::CommandType cmd = payload.getCommand();
        switch (cmd) {
            case network::lobby::CommandType::CONNECT:
                onConnectRequest(clientId);
                break;
            case network::lobby::CommandType::CREATE_LOBBY:
                onCreateLobby(clientId, payload);
                break;
            case network::lobby::CommandType::JOIN_LOBBY:
                onJoinLobby(clientId, payload);
                break;
            case network::lobby::CommandType::LEAVE_LOBBY:
                onLeaveLobby(clientId, payload);
                break;
            case network::lobby::CommandType::LAUNCH_GAME:
                onLaunchGame(clientId, payload);
                break;
            case network::lobby::CommandType::DELETE_LOBBY:
                onDeleteLobby(clientId, payload);
                break;
            case network::lobby::CommandType::LOBBY_CHAT:
                onLobbyChat(clientId, payload);
                break;
            case network::lobby::CommandType::CHANGE_MODE:
                onChangeMode(clientId, payload);
                break;
            default:
                std::cerr << "Unknown command: " << static_cast<int>(cmd) << std::endl;
                break;
        }
    } catch (const std::exception &e) {
        std::cerr << "Message handling error: " << e.what() << std::endl;
    }
}

// CONNECT
void LobbyManager::onConnectRequest(network::TcpClientId clientId) {
    auto response = network::lobby::ProtocolBuilder::connectResponse(true);
    send(clientId, response.data);

    std::lock_guard<std::mutex> lock(_lobbyMutex);

    std::vector<network::lobby::LobbyData> allLobbies;
    for (const auto &kv : _lobbies) {
        allLobbies.push_back(kv.second);
    }
    auto listPacket = network::lobby::ProtocolBuilder::lobbyList(allLobbies);
    send(clientId, listPacket.data);
}

// CREATE_LOBBY
void LobbyManager::onCreateLobby(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);

    try {
        uint8_t gameMode = 0;
        if (payload.data.size() > payload.readPos) {
            gameMode = payload.readU8();
        }

        std::string lobbyName = "";
        if (payload.data.size() > payload.readPos) {
            lobbyName = payload.readString();
        }

        network::lobby::LobbyData newLobby;
        newLobby.id = _nextLobbyId++;
        newLobby.status = static_cast<uint8_t>(network::lobby::ServerStatus::WAITING);
        newLobby.gameMode = gameMode;
        newLobby.setName(lobbyName);
        std::memset(newLobby.playerNames, 0, sizeof(newLobby.playerNames));

        _lobbies[newLobby.id] = newLobby;

        std::cout << "[LobbyManager] Lobby " << (int)newLobby.id << " '" << lobbyName
                  << "' created by Client " << clientId << " with mode "
                  << (gameMode == 1 ? "ENDLESS" : "NORMAL") << std::endl;
        auto response = network::lobby::ProtocolBuilder::createLobbyResponse(true, newLobby);
        send(clientId, response.data);

        broadcastLobbyList();

    } catch (...) {
        auto response = network::lobby::ProtocolBuilder::createLobbyResponse(false);
        send(clientId, response.data);
    }
}

// JOIN_LOBBY
void LobbyManager::onJoinLobby(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        uint8_t lobbyId = payload.readU8();
        std::string playerName = payload.readString();
        if (_lobbies.find(lobbyId) == _lobbies.end()) {
            send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(false).data);
            return;
        }

        if (_clientLobbyMap.find(clientId) != _clientLobbyMap.end()) {
            send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(false).data);
            return;
        }

        auto &lobby = _lobbies[lobbyId];

        if (lobby.status == static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING)) {
            send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(false).data);
            return;
        }

        int emptySlot = -1;
        for (int i = 0; i < 4; ++i) {
            if (lobby.playerNames[i][0] == '\0') {
                emptySlot = i;
                break;
            }
        }

        if (emptySlot != -1) {
            lobby.setPlayerName(emptySlot, playerName);
            _clientLobbyMap[clientId] = {lobbyId, emptySlot};

            send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(true).data);
            broadcastLobbyList();
        } else {
            send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(false).data);
        }

    } catch (...) {
        send(clientId, network::lobby::ProtocolBuilder::joinLobbyResponse(false).data);
    }
}

// LEAVE_LOBBY
void LobbyManager::onLeaveLobby(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        uint8_t lobbyId = payload.readU8();
        auto it = _clientLobbyMap.find(clientId);
        if (it == _clientLobbyMap.end() || it->second.lobbyId != lobbyId) {
            send(clientId, network::lobby::ProtocolBuilder::leaveLobbyResponse(false).data);
            return;
        }

        removePlayerFromLobby(clientId);
        send(clientId, network::lobby::ProtocolBuilder::leaveLobbyResponse(true).data);
        broadcastLobbyList();

    } catch (...) {
        send(clientId, network::lobby::ProtocolBuilder::leaveLobbyResponse(false).data);
    }
}

// LAUNCH_GAME
void LobbyManager::onLaunchGame(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::cout << "[LobbyManager] onLaunchGame called by client " << clientId << std::endl;
    uint8_t lobbyId;
    uint8_t levelId = 1;
    uint16_t gamePort;
    std::vector<std::string> playerNames;
    std::vector<network::TcpClientId> clientsInLobby;

    {
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        try {
            lobbyId = payload.readU8();
            if (payload.data.size() > payload.readPos) {
                levelId = payload.readU8();
            }
            std::cout << "[LobbyManager] Launching lobby " << (int)lobbyId << " with level "
                      << (int)levelId << std::endl;
            // Lobby Exist
            if (_lobbies.find(lobbyId) == _lobbies.end())
                return;
            auto &lobby = _lobbies[lobbyId];

            // Already running?
            if (lobby.status == static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING)) {
                std::cout << "[LobbyManager] Lobby " << (int)lobbyId << " already running"
                          << std::endl;
                return;
            }

            // Client must be in the lobby
            auto it = _clientLobbyMap.find(clientId);
            if (it == _clientLobbyMap.end() || it->second.lobbyId != lobbyId) {
                return;
            }

            lobby.status = static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING);

        } catch (...) {
            return;
        }
    }

    gamePort = allocateGamePort();
    if (gamePort == 0) {
        std::cerr << "[LobbyManager] No available ports for game server" << std::endl;
        setLobbyStatus(lobbyId, network::lobby::ServerStatus::WAITING);
        return;
    }

    {
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        try {
            auto &lobby = _lobbies[lobbyId];
            for (int i = 0; i < 4; ++i) {
                if (lobby.playerNames[i][0] != '\0') {
                    playerNames.emplace_back(lobby.playerNames[i]);
                }
            }

            // Collect clients to notify (copy IDs while holding lock)
            for (const auto &[cid, loc] : _clientLobbyMap) {
                if (loc.lobbyId == lobbyId) {
                    clientsInLobby.push_back(cid);
                }
            }

            std::cout << "[LobbyManager] Launching Game Thread for Lobby " << (int)lobbyId
                      << " on Port " << gamePort << std::endl;
            broadcastLobbyList();

        } catch (...) {
            return;
        }
    } // Mutex released here

    std::promise<bool> serverReady;
    std::future<bool> serverReadyFuture = serverReady.get_future();

    uint8_t gameMode = 0;
    {
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        auto it = _lobbies.find(lobbyId);
        if (it != _lobbies.end()) {
            gameMode = it->second.gameMode;
        }
    }

    std::thread gameThread(
        [this, gamePort, lobbyId, levelId, gameMode, playerNames, &serverReady]() {
            this->runGameServerWithSignal(gamePort, lobbyId, levelId, gameMode, playerNames,
                                          std::move(serverReady));
        });
    gameThread.detach();

    // Wait for server to signal it's ready with timeout
    auto waitStatus = serverReadyFuture.wait_for(std::chrono::seconds(5));
    if (waitStatus != std::future_status::ready || !serverReadyFuture.get()) {
        std::cerr << "[LobbyManager] Failed to start game server on port " << gamePort << std::endl;
        // Port will be released by the game thread when it exits
        setLobbyStatus(lobbyId, network::lobby::ServerStatus::WAITING);
        return;
    }

    // Server is ready
    auto startPacket = network::lobby::ProtocolBuilder::gameStart(gamePort, levelId);
    for (const auto &cid : clientsInLobby) {
        send(cid, startPacket.data);
    }

    std::cout << "[LobbyManager] Game server ready, notified " << clientsInLobby.size()
              << " clients" << std::endl;
}

void LobbyManager::runGameServerWithSignal(uint16_t port, uint8_t lobbyId, uint8_t levelId,
                                           uint8_t gameMode, std::vector<std::string> playerNames,
                                           std::promise<bool> serverReady) {
    std::cout << "[Thread-Lobby-" << (int)lobbyId << "] Thread started, creating RTypeServer..."
              << std::endl;
    try {
        rtype::RTypeServer gameServer;

        std::cout << "[Thread-Lobby-" << (int)lobbyId << "] Setting up game with "
                  << playerNames.size() << " players on level " << (int)levelId << " mode "
                  << (gameMode == 1 ? "ENDLESS" : "NORMAL") << std::endl;
        gameServer.setExpectedPlayers(playerNames);
        gameServer.setLevel(levelId);
        gameServer.setGameMode(gameMode);
        gameServer.setSeed(static_cast<uint32_t>(std::time(nullptr)) + lobbyId);

        std::cout << "[Thread-Lobby-" << (int)lobbyId << "] Starting UDP server on port " << port
                  << "..." << std::endl;
        if (!gameServer.start(port)) {
            std::cerr << "[Thread-Lobby-" << (int)lobbyId
                      << "] Failed to start RTypeServer on port " << port << std::endl;
            serverReady.set_value(false);
            releaseGamePort(port);
            setLobbyStatus(lobbyId, network::lobby::ServerStatus::WAITING);
            return;
        }

        serverReady.set_value(true);
        std::cout << "[Thread-Lobby-" << (int)lobbyId << "] RTypeServer running on port " << port
                  << " - READY!" << std::endl;

        constexpr float TARGET_DELTA = 16.0f;
        auto lastTime = std::chrono::steady_clock::now();
        while (gameServer.isRunning()) {
            auto now = std::chrono::steady_clock::now();
            float deltaTime = std::chrono::duration<float>(now - lastTime).count();
            lastTime = now;

            gameServer.update(deltaTime);

            // Sleep to maintain ~60 FPS
            auto elapsed = std::chrono::steady_clock::now() - now;
            auto sleepTime = std::chrono::milliseconds(static_cast<int>(TARGET_DELTA)) -
                             std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);
            if (sleepTime.count() > 0) {
                std::this_thread::sleep_for(sleepTime);
            }
        }

        gameServer.stop();
        std::cout << "[Thread-Lobby-" << (int)lobbyId << "] Game finished. Thread exiting."
                  << std::endl;

    } catch (const std::exception &e) {
        std::cerr << "[Thread-Lobby-" << (int)lobbyId << "] Exception: " << e.what() << std::endl;
        try {
            serverReady.set_value(false);
        } catch (...) {
        }
    }

    releaseGamePort(port);
    setLobbyStatus(lobbyId, network::lobby::ServerStatus::WAITING);
}

void LobbyManager::onDeleteLobby(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        uint8_t lobbyId = payload.readU8();

        auto it = _lobbies.find(lobbyId);
        if (it == _lobbies.end()) {
            send(clientId, network::lobby::ProtocolBuilder::deleteLobbyResponse(false).data);
            return;
        }

        if (it->second.status == static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING)) {
            send(clientId, network::lobby::ProtocolBuilder::deleteLobbyResponse(false).data);
            return;
        }

        auto responsePacket = network::lobby::ProtocolBuilder::deleteLobbyResponse(true).data;

        for (auto clientIt = _clientLobbyMap.begin(); clientIt != _clientLobbyMap.end();) {
            if (clientIt->second.lobbyId == lobbyId) {
                send(clientIt->first, responsePacket);

                clientIt = _clientLobbyMap.erase(clientIt);
            } else {
                ++clientIt;
            }
        }

        _lobbies.erase(it);

        std::cout << "[LobbyManager] Lobby " << (int)lobbyId << " deleted by Client " << clientId
                  << std::endl;

        broadcastLobbyList();

    } catch (...) {
        send(clientId, network::lobby::ProtocolBuilder::deleteLobbyResponse(false).data);
    }
}

void LobbyManager::onLobbyChat(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        auto it = _clientLobbyMap.find(clientId);
        if (it == _clientLobbyMap.end()) {
            return;
        }

        uint8_t lobbyId = it->second.lobbyId;
        int slotIndex = it->second.slotIndex;

        auto lobbyIt = _lobbies.find(lobbyId);
        if (lobbyIt == _lobbies.end()) {
            return;
        }

        std::string senderName = lobbyIt->second.playerNames[slotIndex];
        std::string message = network::lobby::ProtocolReader::readChatRequest(payload);

        std::cout << "[LobbyManager] Chat in Lobby " << (int)lobbyId << " from " << senderName
                  << ": " << message << std::endl;

        auto broadcastPacket = network::lobby::ProtocolBuilder::broadcastChat(senderName, message);

        for (const auto &[cid, loc] : _clientLobbyMap) {
            if (loc.lobbyId == lobbyId) {
                send(cid, broadcastPacket.data);
            }
        }

    } catch (...) {
    }
}

void LobbyManager::onChangeMode(network::TcpClientId clientId, network::lobby::Payload &payload) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        auto data = network::lobby::ProtocolReader::readChangeModeRequest(payload);

        auto it = _lobbies.find(data.lobbyId);
        if (it == _lobbies.end()) {
            send(clientId, network::lobby::ProtocolBuilder::changeModeResponse(false).data);
            return;
        }

        // Only allow mode change if game is not running
        if (it->second.status == static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING)) {
            send(clientId, network::lobby::ProtocolBuilder::changeModeResponse(false).data);
            return;
        }

        it->second.setGameMode(data.mode);
        std::cout << "[LobbyManager] Lobby " << (int)data.lobbyId << " mode changed to "
                  << (data.mode == network::lobby::GameMode::ENDLESS ? "ENDLESS" : "NORMAL")
                  << std::endl;

        send(clientId, network::lobby::ProtocolBuilder::changeModeResponse(true).data);
        broadcastLobbyList();

    } catch (...) {
        send(clientId, network::lobby::ProtocolBuilder::changeModeResponse(false).data);
    }
}

void LobbyManager::setLobbyStatus(uint8_t lobbyId, network::lobby::ServerStatus status) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);

    auto it = _lobbies.find(lobbyId);
    if (it != _lobbies.end()) {
        it->second.status = static_cast<uint8_t>(status);
        broadcastLobbyList();
    }
}

void LobbyManager::removePlayerFromLobby(network::TcpClientId clientId) {
    auto it = _clientLobbyMap.find(clientId);
    if (it == _clientLobbyMap.end())
        return;
    uint8_t lobbyId = it->second.lobbyId;
    int slotIndex = it->second.slotIndex;

    if (_lobbies.find(lobbyId) != _lobbies.end()) {
        std::memset(_lobbies[lobbyId].playerNames[slotIndex], 0, 32);
    }

    _clientLobbyMap.erase(it);
    broadcastLobbyList();
}

void LobbyManager::broadcastLobbyList() {
    std::vector<network::lobby::LobbyData> allLobbies;
    allLobbies.reserve(_lobbies.size());
    for (const auto &kv : _lobbies) {
        allLobbies.push_back(kv.second);
    }

    auto packet = network::lobby::ProtocolBuilder::lobbyList(allLobbies);
    broadcast(packet.data);
}

uint16_t LobbyManager::allocateGamePort() {
    std::lock_guard<std::mutex> lock(_portMutex);

    for (uint16_t offset = 0; offset < MAX_GAME_PORTS; ++offset) {
        uint16_t port = BASE_GAME_PORT + offset;
        if (_usedPorts.find(port) == _usedPorts.end()) {
            _usedPorts.insert(port);
            return port;
        }
    }
    return 0;
}

void LobbyManager::releaseGamePort(uint16_t port) {
    std::lock_guard<std::mutex> lock(_portMutex);
    _usedPorts.erase(port);
}
} // namespace server