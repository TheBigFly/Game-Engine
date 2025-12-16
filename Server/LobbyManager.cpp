#include <cstring>
#include <thread> 
#include <chrono>

#include "LobbyManager.hpp"
#include <ctime>
#include "RTypeServer.hpp"
#include "../Network/Asio/AsioNetworkFactory.hpp"

namespace server {

    LobbyManager::LobbyManager() {
        std::cout << "[LobbyManager] Constructor called - AsioNetworkFactory initialized" << std::endl;
    }

    bool LobbyManager::start(uint16_t port) {
        onReceive([this](network::TcpClientId id, const std::vector<uint8_t>& data) {
            this->handleMessages(id, data);
        });

        onConnect([this](network::TcpClientId id) {
            this->handleConnect(id);
        });

        onDisconnect([this](network::TcpClientId id) {
            this->handleDisconnect(id);
        });

        return network::AsioTcpServer::start(port);
    }

    void LobbyManager::stop() {
        std::cout << "[LobbyManager] Stopping all game servers..." << std::endl;

        // Stop all UDP game servers
        for (auto& [lobbyId, gameServer] : _gameServers) {
            if (gameServer) {
                std::cout << "[LobbyManager] Stopping game server for lobby " << (int)lobbyId << std::endl;
                gameServer->stop();
            }
        }
        _gameServers.clear();

        // Stop the TCP lobby server
        std::cout << "[LobbyManager] Stopping lobby TCP server..." << std::endl;
        network::AsioTcpServer::stop();
        std::cout << "[LobbyManager] All servers stopped" << std::endl;
    }

    void LobbyManager::poll() {
        // Poll lobby TCP server
        network::AsioTcpServer::poll();

        // Update all active game servers
        for (auto& [lobbyId, gameServer] : _gameServers) {
            if (gameServer && gameServer->isRunning()) {
                gameServer->update(0.016f); // ~60 FPS
            }
        }
    }

    void LobbyManager::handleConnect(network::TcpClientId clientId) {
        std::cout << "[LobbyManager] Client " << clientId << " connected." << std::endl;
    }

    void LobbyManager::handleDisconnect(network::TcpClientId clientId) {
        std::cout << "[LobbyManager] Client " << clientId << " disconnected." << std::endl;
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        removePlayerFromLobby(clientId);
    }

    void LobbyManager::handleMessages(network::TcpClientId clientId, const std::vector<uint8_t>& data) {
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
                default:
                    std::cerr << "Unknown command: " << static_cast<int>(cmd) << std::endl;
                    break;
            }
        } catch (const std::exception& e) {
            std::cerr << "Message handling error: " << e.what() << std::endl;
        }
    }


    // CONNECT
    void LobbyManager::onConnectRequest(network::TcpClientId clientId) {
        auto response = network::lobby::ProtocolBuilder::connectResponse(true);
        send(clientId, response.data);

        std::lock_guard<std::mutex> lock(_lobbyMutex);
        
        std::vector<network::lobby::LobbyData> allLobbies;
        for (const auto& kv : _lobbies) {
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

            std::cout << "[LobbyManager] Lobby " << (int)newLobby.id << " created by Client " << clientId << std::endl;

            auto response = network::lobby::ProtocolBuilder::createLobbyResponse(true, newLobby);
            send(clientId, response.data);

            broadcastLobbyList();

        } catch (...) {
            auto response = network::lobby::ProtocolBuilder::createLobbyResponse(false);
            send(clientId, response.data);
        }
    }

    // JOIN_LOBBY
    void LobbyManager::onJoinLobby(network::TcpClientId clientId, network::lobby::Payload& payload) {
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

            auto& lobby = _lobbies[lobbyId];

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
    void LobbyManager::onLeaveLobby(network::TcpClientId clientId, network::lobby::Payload& payload) {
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
    void LobbyManager::onLaunchGame(network::TcpClientId clientId, network::lobby::Payload& payload) {
        std::lock_guard<std::mutex> lock(_lobbyMutex);
        try {
            uint8_t lobbyId = payload.readU8();

            // Lobby Exist
            if (_lobbies.find(lobbyId) == _lobbies.end()) return;
            auto& lobby = _lobbies[lobbyId];

            // Client must be in the lobby
            auto it = _clientLobbyMap.find(clientId);
            if (it == _clientLobbyMap.end() || it->second.lobbyId != lobbyId) {
                return;
            }

            lobby.status = static_cast<uint8_t>(network::lobby::ServerStatus::RUNNING);

            // UDP port for this game
            uint16_t gamePort = 4200 + lobbyId;
            std::vector<std::string> playerNames;
            for(int i=0; i<4; ++i) {
                if (lobby.playerNames[i][0] != '\0') {
                    playerNames.emplace_back(lobby.playerNames[i]);
                }
            }

            std::cout << "[LobbyManager] Launching Game Thread for Lobby " << (int)lobbyId 
                      << " on Port " << gamePort << std::endl;

            std::cout << "[LobbyManager] Game launched for Lobby " << (int)lobbyId
                      << " by Client " << clientId << " on Port " << gamePort << std::endl;

            // Create and start game server
            std::cout << "[LobbyManager] Creating RTypeServer..." << std::endl;
            auto gameServer = std::make_unique<rtype::RTypeServer>(_networkFactory);
            std::cout << "[LobbyManager] RTypeServer created successfully" << std::endl;

            // Collect player names from lobby
            std::vector<std::string> playerNames;
            for (int i = 0; i < 4; i++) {
                if (lobby.playerNames[i][0] != '\0') {
                    playerNames.push_back(std::string(lobby.playerNames[i]));
                }
            }

            std::cout << "[LobbyManager] Setting expected players..." << std::endl;
            gameServer->setExpectedPlayers(playerNames);
            std::cout << "[LobbyManager] Setting level..." << std::endl;
            gameServer->setLevel(1);  // Default level
            std::cout << "[LobbyManager] Setting seed..." << std::endl;
            gameServer->setSeed(static_cast<uint32_t>(std::time(nullptr)));
            std::cout << "[LobbyManager] Configuration complete, starting server..." << std::endl;

            if (gameServer->start(gamePort)) {
                _gameServers[lobbyId] = std::move(gameServer);
                std::cout << "[LobbyManager] Game server started on port " << gamePort << std::endl;
            } else {
                std::cerr << "[LobbyManager] Failed to start game server on port " << gamePort << std::endl;
                return;
            }

            // GAME_START
            auto startPacket = network::lobby::ProtocolBuilder::gameStart(gamePort);

            for (const auto& [cid, loc] : _clientLobbyMap) {
                if (loc.lobbyId == lobbyId) {
                    send(cid, startPacket.data);
                }
            }

            broadcastLobbyList();

        } catch (const std::exception& e) {
            std::cerr << "[LobbyManager] Exception in onLaunchGame: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "[LobbyManager] Unknown exception in onLaunchGame" << std::endl;
        }
    }


    void LobbyManager::runGameServer(uint16_t port, uint8_t lobbyId, std::vector<std::string> playerNames) {
        try {
            network::AsioNetworkFactory networkFactory;
            rtype::RTypeServer gameServer(networkFactory);

            gameServer.setExpectedPlayers(playerNames);
            gameServer.setLevel(1);
            gameServer.setSeed(static_cast<uint32_t>(std::time(nullptr)) + lobbyId);

            if (gameServer.start(port)) {
                std::cout << "[Thread-Lobby-" << (int)lobbyId << "] RTypeServer running." << std::endl;

                auto now = std::chrono::steady_clock::now();
                auto lastTime = std::chrono::steady_clock::now();
                float deltaTime = 16.0;
                
                while (gameServer.isRunning()) {
                    lastTime = std::chrono::steady_clock::now();

                    gameServer.update(deltaTime); // ACHILLE : gameServer.update();
                    
                    now = std::chrono::steady_clock::now();
                    std::this_thread::sleep_for(deltaTime - std::chrono::duration<float>(now - lastTime).count());
                }

                gameServer.stop();

            } else {
                std::cerr << "[Thread-Lobby-" << (int)lobbyId << "] Failed to start RTypeServer on port " << port << std::endl;
            }

            std::cout << "[Thread-Lobby-" << (int)lobbyId << "] Game finished. Thread exiting." << std::endl;

        } catch (const std::exception& e) {
            std::cerr << "[Thread-Lobby-" << (int)lobbyId << "] Exception: " << e.what() << std::endl;
        }

        setLobbyStatus(lobbyId, network::lobby::ServerStatus::WAITING);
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
        if (it == _clientLobbyMap.end()) return;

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
        
        for (const auto& kv : _lobbies) {
            allLobbies.push_back(kv.second);
        }

        auto packet = network::lobby::ProtocolBuilder::lobbyList(allLobbies);
        broadcast(packet.data);
    }
}
