#include "LobbyClient.hpp"
#include <unistd.h>

LobbyClient::LobbyClient(network::INetworkFactory& factory) {
    _network = factory.createClient();

    _network->onConnect([this]() {
        onConnected();
    });

    _network->onDisconnect([this]() {
        onDisconnected();
    });

    _network->onReceive([this](const network::Packet& packet) {
        onPacketReceived(packet);
    });

    _network->onError([](const std::string& error) {
        std::cerr << "[LobbyClient] Network error: " << error << std::endl;
    });
}

bool LobbyClient::connect(const std::string& host, uint16_t port) {
    std::cout << "[LobbyClient] Connecting to " << host << ":" << port << std::endl;
    return _network->connect(host, port);
}

void LobbyClient::disconnect() {
    _network->disconnect();
}

bool LobbyClient::isConnected() const {
    return _network->isConnected();
}

void LobbyClient::update() {
    _network->poll();
}

void LobbyClient::onConnected() {
    std::cout << "[LobbyClient] Connected to lobby server!" << std::endl;

    network::Packet packet(network::PacketType::LOBBY_CONNECT);
    _network->send(packet);
}

void LobbyClient::onDisconnected() {
    std::cout << "[LobbyClient] Disconnected from lobby server" << std::endl;
    _lobbies.clear();
    _currentLobby = nullptr;
}

void LobbyClient::onPacketReceived(const network::Packet& packet) {
    network::Packet pkt = packet;

    switch (pkt.getType()) {
        case network::PacketType::LOBBY_CONNECT:
            handleConnectResponse(pkt);
            break;

        case network::PacketType::LOBBY_LIST:
            handleLobbyList(pkt);
            break;

        case network::PacketType::LOBBY_CREATE:
            handleLobbyCreateAck(pkt);
            break;

        case network::PacketType::LOBBY_JOIN:
            handleLobbyJoinAck(pkt);
            break;

        case network::PacketType::LOBBY_GAME_START:
            handleGameStart(pkt);
            break;

        case network::PacketType::LOBBY_GAME_END:
            handleGameEnd(pkt);
            break;

        case network::PacketType::LOBBY_LEAVE:
            handleLobbyLeaveAck(pkt);
            break;

        default:
            std::cerr << "[LobbyClient] Unknown packet type: "
                      << static_cast<int>(pkt.getType()) << std::endl;
            break;
    }
}

void LobbyClient::createLobby(const std::string& playerName) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected to server" << std::endl;
        return;
    }

    std::cout << "[LobbyClient] Creating lobby with name: " << playerName << std::endl;

    network::Packet packet(network::PacketType::LOBBY_CREATE);
    network::payload::LobbyCreate create(playerName.c_str());

    packet << create.name_size;
    for (uint8_t i = 0; i < create.name_size; i++) {
        packet << create.name[i];
    }

    _network->send(packet);
}

void LobbyClient::joinLobby(uint8_t lobby_id) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected to server" << std::endl;
        return;
    }
    //debug join
    std::cout << "[LobbyClient] Joining lobby " << (int)lobby_id << std::endl;

    network::Packet packet(network::PacketType::LOBBY_JOIN);
    network::payload::LobbyJoin join(lobby_id);

    packet << join.lobby_id;

    _network->send(packet);
}

void LobbyClient::leaveLobby(uint8_t server_id) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected to server" << std::endl;
        return;
    }
    //debug leave
    std::cout << "[LobbyClient] Leaving lobby " << (int)server_id << std::endl;

    network::Packet packet(network::PacketType::LOBBY_LEAVE);
    network::payload::LobbyLeave leave(server_id);

    packet << leave.server_id;

    _network->send(packet);
}

void LobbyClient::launchGame(uint8_t server_id) {
    if (!isConnected()) {
        std::cerr << "[LobbyClient] Not connected to server" << std::endl;
        return;
    }

    //debug launch
    std::cout << "[LobbyClient] Launching game for lobby " << (int)server_id << std::endl;

    network::Packet packet(network::PacketType::LOBBY_LAUNCH);
    network::payload::LobbyLaunch launch(server_id);

    packet << launch.server_id;

    _network->send(packet);
}

void LobbyClient::handleConnectResponse(network::Packet packet) {
    network::payload::ConnectResponse response;
    packet >> response.status;

    if (response.status == 0x01) {
        std::cout << "[LobbyClient] Connection accepted!" << std::endl;
    } else {
        std::cerr << "[LobbyClient] Connection refused by server" << std::endl;
        disconnect();
    }
}

void LobbyClient::handleLobbyList(network::Packet packet) {
    network::payload::LobbyList list;

    packet >> list.lobby_count;
    //debug Lobby list
    std::cout << "[LobbyClient] Received lobby list: " << (int)list.lobby_count << " lobbies" << std::endl;

    _lobbies.clear();

    for (uint8_t i = 0; i < list.lobby_count; i++) {
        network::payload::LobbyInfo lobby;
        packet >> lobby.server_id;
        packet >> lobby.status;
        for (int j = 0; j < 32; j++) 
            packet >> lobby.client_name_0[j];
        for (int j = 0; j < 32; j++) 
            packet >> lobby.client_name_1[j];
        for (int j = 0; j < 32; j++) 
            packet >> lobby.client_name_2[j];
        for (int j = 0; j < 32; j++) 
            packet >> lobby.client_name_3[j];

        _lobbies.push_back(lobby);

        std::cout << "  [" << (int)lobby.server_id << "] "
                  << (lobby.status == 0 ? "WAITING" : "RUNNING")
                  << " (" << lobby.getPlayerCount() << "/4)" << std::endl;
    }

    if (_onLobbyList) {
        _onLobbyList(_lobbies);
    }
}

void LobbyClient::handleLobbyCreateAck(network::Packet packet) {
    network::payload::LobbyCreateAck ack;
    packet >> ack.status;

    if (ack.status == 0x00) {
        std::cerr << "[LobbyClient] Failed to create lobby" << std::endl;
        if (_onLobbyJoinFailed) {
            _onLobbyJoinFailed();
        }
        return;
    }

    packet >> ack.lobby.server_id;
    packet >> ack.lobby.status;
    for (int j = 0; j < 32; j++) 
        packet >> ack.lobby.client_name_0[j];
    for (int j = 0; j < 32; j++) 
        packet >> ack.lobby.client_name_1[j];
    for (int j = 0; j < 32; j++) 
        packet >> ack.lobby.client_name_2[j];
    for (int j = 0; j < 32; j++) 
        packet >> ack.lobby.client_name_3[j];
    
    //debug create
    std::cout << "[LobbyClient] Successfully created lobby #" << (int)ack.lobby.server_id << std::endl;
    std::cout << "  Players:" << std::endl;
    for (int i = 0; i < 4; i++) {
        const char* name = ack.lobby.getClientName(i);
        if (name[0] != '\0') {
            std::cout << "    - " << name << std::endl;
        }
    }

    _lobbies.push_back(ack.lobby);
    _currentLobby = &_lobbies.back();

    if (_onLobbyJoined) {
        _onLobbyJoined(ack.lobby);
    }
}

void LobbyClient::handleLobbyJoinAck(network::Packet packet) {
    network::payload::LobbyJoinAck ack;
    packet >> ack.status;

    if (ack.status == 0x00) {
        std::cerr << "[LobbyClient] Failed to join lobby" << std::endl;
        if (_onLobbyJoinFailed) {
            _onLobbyJoinFailed();
        }
        return;
    }

    std::cout << "[LobbyClient] Successfully joined lobby!" << std::endl;

    // Server should send updated LOBBY_LIST after join
}

void LobbyClient::handleGameStart(network::Packet packet) {
    std::cout << "[LobbyClient] 🎮 GAME STARTING!" << std::endl;

    if (_onGameStart) {
        _onGameStart();
    }
}

void LobbyClient::handleGameEnd(network::Packet packet) {
    network::payload::LobbyGameEnd end;
    packet >> end.code_info;

    std::cout << "[LobbyClient] Game ended: "
              << (end.code_info == 0x01 ? "🏆 VICTORY" : "💀 DEFEAT") << std::endl;

    if (_onGameEnd) {
        _onGameEnd(end.code_info);
    }
}

void LobbyClient::handleLobbyLeaveAck(network::Packet packet) {
    network::payload::LobbyLeaveAck ack;
    packet >> ack.status;

    if (ack.status == 0x01) {
        std::cout << "[LobbyClient] Successfully left lobby" << std::endl;
        _currentLobby = nullptr;
    } else {
        std::cerr << "[LobbyClient] Failed to leave lobby" << std::endl;
    }
}

void LobbyClient::onLobbyList(LobbyListCallback cb) {
    _onLobbyList = cb;
}

void LobbyClient::onLobbyJoined(LobbyJoinedCallback cb) {
    _onLobbyJoined = cb;
}

void LobbyClient::onLobbyJoinFailed(LobbyJoinFailedCallback cb) {
    _onLobbyJoinFailed = cb;
}

void LobbyClient::onGameStart(GameStartCallback cb) {
    _onGameStart = cb;
}

void LobbyClient::onGameEnd(GameEndCallback cb) {
    _onGameEnd = cb;
}
