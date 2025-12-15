#ifndef LOBBY_MANAGER_HPP
#define LOBBY_MANAGER_HPP

#include "../Network/Asio/AsioTcpServer.hpp"
#include "../Network/Protocol/LobbyTypes.hpp"
#include <unordered_map>
#include <mutex>
#include <iostream>
#include <vector>
#include <string>

namespace server {

    class LobbyManager : public network::AsioTcpServer {
        public:
        LobbyManager();
        ~LobbyManager() override = default;

        bool start(uint16_t port) override;

    private:
        // lobby data
        std::unordered_map<uint8_t, network::lobby::LobbyData> _lobbies;
        
        // Where a client is: ClientId -> {LobbyId, SlotIndex}
        struct PlayerLocation {
            uint8_t lobbyId;
            int slotIndex;
        };
        std::unordered_map<network::TcpClientId, PlayerLocation> _clientLobbyMap;

        uint8_t _nextLobbyId = 1;
        std::mutex _lobbyMutex;

        // Protocol Handling
        void handleMessages(network::TcpClientId clientId, const std::vector<uint8_t>& data);
        void handleConnect(network::TcpClientId clientId);
        void handleDisconnect(network::TcpClientId clientId);

        // CONNECT
        void onConnectRequest(network::TcpClientId clientId);
        // CREATE_LOBBY empty
        void onCreateLobby(network::TcpClientId clientId);
        // JOIN_LOBBY
        void onJoinLobby(network::TcpClientId clientId, network::lobby::Payload& payload);
        // LEAVE_LOBBY
        void onLeaveLobby(network::TcpClientId clientId, network::lobby::Payload& payload);
        // LAUNCH_GAME
        void onLaunchGame(network::TcpClientId clientId, network::lobby::Payload& payload);
        // LOBBY_LIST
        void broadcastLobbyList();
        void removePlayerFromLobby(network::TcpClientId clientId);

        // Runnig game 
        void runGameServer(uint16_t port, uint8_t lobbyId, std::vector<std::string> playerNames);
        void setLobbyStatus(uint8_t lobbyId, network::lobby::ServerStatus status);
    };
}

#endif