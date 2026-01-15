#ifndef LOBBY_MANAGER_HPP
#define LOBBY_MANAGER_HPP

#include "../../Lib/Network/Asio/AsioTcpServer.hpp"
#include "../../Lib/Network/Protocol/LobbyTypes.hpp"
#include "BombermanGame.hpp"
#include <atomic>
#include <future>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace server {

struct GameInstance {
    std::unique_ptr<bomberman::BombermanGame> game;
    std::unique_ptr<std::thread> gameThread;
    uint8_t lobbyId = 0;
    uint16_t port = 0;
    std::atomic<bool> running{false};
};

class LobbyManager : public network::AsioTcpServer {
  public:
    LobbyManager();
    ~LobbyManager() override;

    bool start(uint16_t port) override;

  private:
    std::unordered_map<uint8_t, network::lobby::LobbyData> _lobbies;

    // Where a client is: ClientId -> {LobbyId, SlotIndex}
    struct PlayerLocation {
        uint8_t lobbyId;
        int slotIndex;
    };
    std::unordered_map<network::TcpClientId, PlayerLocation> _clientLobbyMap;

    uint8_t _nextLobbyId = 1;
    std::mutex _lobbyMutex;

    // Port management for game servers
    static constexpr uint16_t BASE_GAME_PORT = 4200;
    static constexpr uint16_t MAX_GAME_PORTS = 50;
    std::unordered_set<uint16_t> _usedPorts;
    std::mutex _portMutex;

    uint16_t allocateGamePort();
    void releaseGamePort(uint16_t port);

    // Protocol Handling
    void handleMessages(network::TcpClientId clientId, const std::vector<uint8_t> &data);
    void handleConnect(network::TcpClientId clientId);
    void handleDisconnect(network::TcpClientId clientId);

    // CONNECT
    void onConnectRequest(network::TcpClientId clientId);
    // CREATE_LOBBY empty
    void onCreateLobby(network::TcpClientId clientId);
    // JOIN_LOBBY
    void onJoinLobby(network::TcpClientId clientId, network::lobby::Payload &payload);
    // LEAVE_LOBBY
    void onLeaveLobby(network::TcpClientId clientId, network::lobby::Payload &payload);
    // LAUNCH_GAME
    void onLaunchGame(network::TcpClientId clientId, network::lobby::Payload &payload);
    // DELETE_LOBBY
    void onDeleteLobby(network::TcpClientId clientId, network::lobby::Payload &payload);
    // LOBBY_CHAT
    void onLobbyChat(network::TcpClientId clientId, network::lobby::Payload &payload);

    // LOBBY_LIST
    void broadcastLobbyList();
    void removePlayerFromLobby(network::TcpClientId clientId);

    void setLobbyStatus(uint8_t lobbyId, network::lobby::ServerStatus status);

    // Game Instance Management
    std::unordered_map<uint8_t, std::unique_ptr<GameInstance>> _gameInstances;
    std::mutex _gameMutex;

    void startGameInstance(uint8_t lobbyId, uint16_t gamePort,
                           const std::vector<std::string> &playerNames);
    void stopGameInstance(uint8_t lobbyId);
    void onGameEnd(uint8_t lobbyId, uint8_t winnerId, bool isTimeout, uint8_t winnerLives);
    void cleanupFinishedGames();
};
} // namespace server

#endif