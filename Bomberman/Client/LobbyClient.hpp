#ifndef LOBBY_CLIENT_HPP
#define LOBBY_CLIENT_HPP

#include "../../Lib/Network/Asio/AsioTcpClient.hpp"
#include "../../Lib/Network/Protocol/LobbyTypes.hpp"
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace network {
class INetworkFactory;
}

namespace lobby_helper {
inline int getPlayerCount(const network::lobby::LobbyData &lobby) {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (lobby.playerNames[i][0] != '\0') {
            count++;
        }
    }
    return count;
}

inline const char *getClientName(const network::lobby::LobbyData &lobby, int index) {
    if (index >= 0 && index < 4) {
        return lobby.playerNames[index];
    }
    return "";
}
} // namespace lobby_helper

class LobbyClient : public network::AsioTcpClient {
  public:
    using LobbyJoinedCallback = std::function<void(const network::lobby::LobbyData &)>;
    using GameStartCallback = std::function<void(uint16_t udpPort, uint8_t levelId)>;
    using LobbyListCallback = std::function<void(const std::vector<network::lobby::LobbyData> &)>;
    using LobbyDeletedCallback = std::function<void()>;
    using LobbyChatCallback = std::function<void(const std::string &, const std::string &)>;

    explicit LobbyClient(network::INetworkFactory &factory);
    ~LobbyClient() override;

    bool connect(const std::string &host, uint16_t port) override;

    void createLobby(const std::string &playerName,
                     network::lobby::GameMode mode = network::lobby::GameMode::NORMAL,
                     const std::string &lobbyName = "");
    void joinLobby(uint8_t lobbyId, const std::string &playerName = "Player");
    void leaveLobby(uint8_t lobbyId);
    void deleteLobby(uint8_t lobbyId);
    void launchGame(uint8_t lobbyId, uint8_t levelId = 1);
    void sendChat(const std::string &message);
    void changeMode(uint8_t lobbyId, network::lobby::GameMode mode);

    void setPlayerName(const std::string &name) { _playerName = name; }
    std::string getPlayerName() const { return _playerName; }

    const std::vector<network::lobby::LobbyData> &getLobbies() const;
    const network::lobby::LobbyData *getCurrentLobby() const;

    void onLobbyJoined(LobbyJoinedCallback callback);
    void onGameStart(GameStartCallback callback);
    void onLobbyList(LobbyListCallback callback);
    void onLobbyDeleted(LobbyDeletedCallback callback);
    void onLobbyChat(LobbyChatCallback callback);

    void update();

  protected:
    void onTcpConnect() override;
    void onTcpDisconnect() override;
    void onTcpReceive(const std::vector<uint8_t> &data) override;
    void onTcpError(const std::string &error) override;

  private:
    void handleIncomingMessage(const std::vector<uint8_t> &data);

    void handleConnectResponse(network::lobby::Payload &payload);
    void handleLobbyList(network::lobby::Payload &payload);
    void handleCreateLobbyResponse(network::lobby::Payload &payload);
    void handleJoinLobbyResponse(network::lobby::Payload &payload);
    void handleDeleteLobbyResponse(network::lobby::Payload &payload);
    void handleGameStart(network::lobby::Payload &payload);
    void handleGameEnd(network::lobby::Payload &payload);
    void handleLeaveLobbyResponse(network::lobby::Payload &payload);
    void handleLobbyChat(network::lobby::Payload &payload);
    void handleChangeModeResponse(network::lobby::Payload &payload);

    std::vector<network::lobby::LobbyData> _lobbies;
    std::optional<network::lobby::LobbyData> _currentLobby;
    std::string _playerName;

    LobbyJoinedCallback _lobbyJoinedCallback;
    GameStartCallback _gameStartCallback;
    LobbyListCallback _lobbyListCallback;
    LobbyDeletedCallback _lobbyDeletedCallback;
    LobbyChatCallback _lobbyChatCallback;

    bool _waitingForJoinUpdate = false;
    uint8_t _pendingJoinLobbyId = 0;
    network::lobby::GameMode _pendingGameMode = network::lobby::GameMode::NORMAL;
};

#endif // LOBBY_CLIENT_HPP