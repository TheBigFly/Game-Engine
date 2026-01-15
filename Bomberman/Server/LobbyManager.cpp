#include <chrono>
#include <cstring>
#include <future>
#include <thread>

#include "LobbyManager.hpp"

namespace server {

LobbyManager::LobbyManager() {}

LobbyManager::~LobbyManager() {
    std::lock_guard<std::mutex> lock(_gameMutex);
    for (auto &[lobbyId, instance] : _gameInstances) {
        if (instance && instance->running) {
            instance->running = false;
            if (instance->game) {
                instance->game->stop();
            }
            if (instance->gameThread && instance->gameThread->joinable()) {
                instance->gameThread->join();
            }
        }
    }
    _gameInstances.clear();
}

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
                onCreateLobby(clientId);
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
void LobbyManager::onCreateLobby(network::TcpClientId clientId) {
    std::lock_guard<std::mutex> lock(_lobbyMutex);

    try {
        network::lobby::LobbyData newLobby;
        newLobby.id = _nextLobbyId++;
        newLobby.status = static_cast<uint8_t>(network::lobby::ServerStatus::WAITING);
        std::memset(newLobby.playerNames, 0, sizeof(newLobby.playerNames));

        _lobbies[newLobby.id] = newLobby;

        std::cout << "[LobbyManager] Lobby " << (int)newLobby.id << " created by Client "
                  << clientId << std::endl;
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

    std::lock_guard<std::mutex> lock(_lobbyMutex);
    try {
        uint8_t lobbyId = payload.readU8();

        auto lobbyIt = _lobbies.find(lobbyId);
        if (lobbyIt == _lobbies.end()) {
            std::cerr << "[LobbyManager] Lobby " << (int)lobbyId << " not found" << std::endl;
            return;
        }

        if (lobbyIt->second.status == static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING)) {
            std::cerr << "[LobbyManager] Lobby " << (int)lobbyId << " is already running"
                      << std::endl;
            return;
        }

        std::vector<std::string> playerNames;
        for (int i = 0; i < 4; ++i) {
            if (lobbyIt->second.playerNames[i][0] != '\0') {
                playerNames.push_back(lobbyIt->second.playerNames[i]);
            }
        }

        if (playerNames.size() < 2) {
            std::cerr << "[LobbyManager] Need at least 2 players to start game" << std::endl;
            return;
        }

        uint16_t gamePort = allocateGamePort();
        if (gamePort == 0) {
            std::cerr << "[LobbyManager] No available ports for game server" << std::endl;
            return;
        }

        lobbyIt->second.status = static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING);
        broadcastLobbyList();

        startGameInstance(lobbyId, gamePort, playerNames);

        auto gameStartPacket = network::lobby::ProtocolBuilder::gameStart(gamePort);
        for (const auto &[cid, loc] : _clientLobbyMap) {
            if (loc.lobbyId == lobbyId) {
                send(cid, gameStartPacket.data);
            }
        }

        std::cout << "[LobbyManager] Game started for Lobby " << (int)lobbyId << " on port "
                  << gamePort << " with " << playerNames.size() << " players" << std::endl;

    } catch (const std::exception &e) {
        std::cerr << "[LobbyManager] Launch game error: " << e.what() << std::endl;
    }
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

// LOBBY_CHAT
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

void LobbyManager::startGameInstance(uint8_t lobbyId, uint16_t gamePort,
                                     const std::vector<std::string> &playerNames) {
    std::lock_guard<std::mutex> lock(_gameMutex);

    auto instance = std::make_unique<GameInstance>();
    instance->lobbyId = lobbyId;
    instance->port = gamePort;
    instance->game = std::make_unique<bomberman::BombermanGame>();
    instance->game->setExpectedPlayers(playerNames);

    instance->game->setGameEndCallback(
        [this, lobbyId](uint8_t winnerId, bool isTimeout, uint8_t winnerLives) {
            onGameEnd(lobbyId, winnerId, isTimeout, winnerLives);
        });

    if (!instance->game->start(gamePort)) {
        std::cerr << "[LobbyManager] Failed to start game on port " << gamePort << std::endl;
        releaseGamePort(gamePort);
        return;
    }

    instance->running = true;

    auto *gamePtr = instance->game.get();
    auto *runningPtr = &instance->running;

    instance->gameThread = std::make_unique<std::thread>([gamePtr, runningPtr]() {
        auto lastTime = std::chrono::steady_clock::now();
        while (*runningPtr && gamePtr->isRunning()) {
            auto now = std::chrono::steady_clock::now();
            float deltaTime =
                std::chrono::duration<float>(now - lastTime).count();
            lastTime = now;

            gamePtr->update(deltaTime);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    });

    _gameInstances[lobbyId] = std::move(instance);
    std::cout << "[LobbyManager] Game instance started for lobby " << (int)lobbyId << std::endl;
}

void LobbyManager::stopGameInstance(uint8_t lobbyId) {
    std::lock_guard<std::mutex> lock(_gameMutex);

    auto it = _gameInstances.find(lobbyId);
    if (it == _gameInstances.end()) {
        return;
    }

    if (it->second->running) {
        it->second->running = false;
        if (it->second->game) {
            it->second->game->stop();
        }
        if (it->second->gameThread && it->second->gameThread->joinable()) {
            it->second->gameThread->join();
        }
    }

    releaseGamePort(it->second->port);
    _gameInstances.erase(it);

    std::cout << "[LobbyManager] Game instance stopped for lobby " << (int)lobbyId << std::endl;
}

void LobbyManager::onGameEnd(uint8_t lobbyId, uint8_t winnerId, bool isTimeout,
                             uint8_t winnerLives) {
    std::cout << "[LobbyManager] Game ended for lobby " << (int)lobbyId << ". Winner: Player "
              << (int)winnerId << " (timeout: " << (isTimeout ? "yes" : "no") << ")" << std::endl;

    {
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        auto lobbyIt = _lobbies.find(lobbyId);
        if (lobbyIt != _lobbies.end()) {
            lobbyIt->second.status =
                static_cast<uint8_t>(network::lobby::ServerStatus::WAITING);

            network::lobby::GameResult result = (winnerId != 0)
                                                    ? network::lobby::GameResult::VICTORY
                                                    : network::lobby::GameResult::DEFEAT;

            auto gameEndPacket = network::lobby::ProtocolBuilder::gameEnd(result);
            for (const auto &[cid, loc] : _clientLobbyMap) {
                if (loc.lobbyId == lobbyId) {
                    send(cid, gameEndPacket.data);
                }
            }

            broadcastLobbyList();
        }
    }

    std::thread([this, lobbyId]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        stopGameInstance(lobbyId);
    }).detach();
}

void LobbyManager::cleanupFinishedGames() {
    std::lock_guard<std::mutex> lock(_gameMutex);

    std::vector<uint8_t> toRemove;
    for (auto &[lobbyId, instance] : _gameInstances) {
        if (instance && !instance->running) {
            toRemove.push_back(lobbyId);
        }
    }

    for (uint8_t lobbyId : toRemove) {
        auto it = _gameInstances.find(lobbyId);
        if (it != _gameInstances.end()) {
            if (it->second->gameThread && it->second->gameThread->joinable()) {
                it->second->gameThread->join();
            }
            releaseGamePort(it->second->port);
            _gameInstances.erase(it);
        }
    }
}

} // namespace server