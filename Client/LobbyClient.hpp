#ifndef LOBBY_CLIENT_HPP
#define LOBBY_CLIENT_HPP

#include "../Network/Interface/ITcpClient.hpp"
#include "../Network/Protocol/LobbyTypes.hpp"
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

class LobbyClient : public network::ITcpClient {
  public:
    using LobbyJoinedCallback = std::function<void(const network::lobby::LobbyData &)>;
    using GameStartCallback = std::function<void(uint16_t udpPort)>;
    using LobbyListCallback = std::function<void(const std::vector<network::lobby::LobbyData> &)>;

    explicit LobbyClient(network::INetworkFactory &factory);
    ~LobbyClient() override;

    // ITcpClient interface implementation
    bool connect(const std::string &host, uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;
    void send(const std::vector<uint8_t> &data) override;
    void poll() override;
    void onReceive(ReceiveCallback callback) override;
    void onConnect(ConnectCallback callback) override;
    void onDisconnect(DisconnectCallback callback) override;
    void onError(ErrorCallback callback) override;

    // Lobby-specific methods
    void createLobby(const std::string &playerName);
    void joinLobby(uint8_t lobbyId, const std::string &playerName = "Player");
    void leaveLobby(uint8_t lobbyId);
    void launchGame(uint8_t lobbyId);

    const std::vector<network::lobby::LobbyData> &getLobbies() const;
    const network::lobby::LobbyData *getCurrentLobby() const;

    void onLobbyJoined(LobbyJoinedCallback callback);
    void onGameStart(GameStartCallback callback);
    void onLobbyList(LobbyListCallback callback);

    void update();

  private:
    void handleIncomingMessage(const std::vector<uint8_t> &data);
    void onConnected();
    void onDisconnected();
    void onError(const std::string &error);

    std::unique_ptr<network::ITcpClient> _tcpClient;

    std::vector<network::lobby::LobbyData> _lobbies;
    std::optional<network::lobby::LobbyData> _currentLobby;
    std::string _playerName;

    LobbyJoinedCallback _lobbyJoinedCallback;
    GameStartCallback _gameStartCallback;
    LobbyListCallback _lobbyListCallback;

    // ITcpClient callbacks (external)
    ReceiveCallback _externalReceiveCallback;
    ConnectCallback _externalConnectCallback;
    DisconnectCallback _externalDisconnectCallback;
    ErrorCallback _externalErrorCallback;

    bool _connected = false;
    bool _waitingForJoinUpdate = false;
    uint8_t _pendingJoinLobbyId = 0;
};

#endif // LOBBY_CLIENT_HPP
