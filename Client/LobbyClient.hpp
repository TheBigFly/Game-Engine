#ifndef LOBBY_CLIENT_HPP
#define LOBBY_CLIENT_HPP

#include "../Network/Interface/IClient.hpp"
#include "../Network/Interface/NetworkFactory.hpp"
#include "../Network/Protocol/Packet.hpp"
#include "../Network/Protocol/PacketType.hpp"
#include "../Network/Protocol/PayloadTypes.hpp"

#include <vector>
#include <functional>
#include <iostream>
#include <memory>

class LobbyClient {
public:
    explicit LobbyClient(network::INetworkFactory& factory);
    ~LobbyClient() = default;

    bool connect(const std::string& host, uint16_t port);
    void disconnect();
    bool isConnected() const;

    void createLobby(const std::string& playerName);
    void joinLobby(uint8_t lobby_id);
    void leaveLobby(uint8_t server_id);
    void launchGame(uint8_t server_id);

    const std::vector<network::payload::LobbyInfo>& getLobbies() const { return _lobbies; }
    const network::payload::LobbyInfo* getCurrentLobby() const { return _currentLobby; }
    bool isInLobby() const { return _currentLobby != nullptr; }

    using LobbyListCallback = std::function<void(const std::vector<network::payload::LobbyInfo>&)>;
    using LobbyJoinedCallback = std::function<void(const network::payload::LobbyInfo&)>;
    using LobbyJoinFailedCallback = std::function<void()>;
    using GameStartCallback = std::function<void()>;
    using GameEndCallback = std::function<void(uint8_t code_info)>;

    void onLobbyList(LobbyListCallback cb);
    void onLobbyJoined(LobbyJoinedCallback cb);
    void onLobbyJoinFailed(LobbyJoinFailedCallback cb);
    void onGameStart(GameStartCallback cb);
    void onGameEnd(GameEndCallback cb);

    void update();

private:
    void onConnected();
    void onDisconnected();
    void onPacketReceived(const network::Packet& packet);

    void handleConnectResponse(network::Packet packet);
    void handleLobbyList(network::Packet packet);
    void handleLobbyCreateAck(network::Packet packet);
    void handleLobbyJoinAck(network::Packet packet);
    void handleGameStart(network::Packet packet);
    void handleGameEnd(network::Packet packet);
    void handleLobbyLeaveAck(network::Packet packet);

    network::IClientPtr _network;
    std::vector<network::payload::LobbyInfo> _lobbies;
    network::payload::LobbyInfo* _currentLobby = nullptr;

    LobbyListCallback _onLobbyList;
    LobbyJoinedCallback _onLobbyJoined;
    LobbyJoinFailedCallback _onLobbyJoinFailed;
    GameStartCallback _onGameStart;
    GameEndCallback _onGameEnd;
};

#endif // LOBBY_CLIENT_HPP
