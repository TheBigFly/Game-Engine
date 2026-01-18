#include "../../Lib/Network/Protocol/LobbyTypes.hpp"
#include <cstring>
#include <gtest/gtest.h>

using namespace network::lobby;

TEST(LobbyProtocolTest, ConnectSerialization) {
    Payload req = ProtocolBuilder::connect();
    EXPECT_EQ(req.getCommand(), CommandType::CONNECT);

    Payload res = ProtocolBuilder::connectResponse(true);
    // On consomme la commande pour avancer le curseur
    res.getCommand();
    EXPECT_TRUE(ProtocolReader::readConnectResponse(res));

    Payload resKO = ProtocolBuilder::connectResponse(false);
    resKO.getCommand(); // IMPORTANT : Avancer le curseur
    EXPECT_FALSE(ProtocolReader::readConnectResponse(resKO));
}

TEST(LobbyProtocolTest, LobbyListSerialization) {
    std::vector<LobbyData> lobbies;
    LobbyData l1;
    l1.id = 1;
    l1.setPlayerName(0, "Alice");
    LobbyData l2;
    l2.id = 5;
    l2.setPlayerName(0, "Bob");
    lobbies.push_back(l1);
    lobbies.push_back(l2);

    Payload p = ProtocolBuilder::lobbyList(lobbies);
    EXPECT_EQ(p.getCommand(), CommandType::LOBBY_LIST); // Avance le curseur

    std::vector<LobbyData> result = ProtocolReader::readLobbyList(p);
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0].id, 1);
}

TEST(LobbyProtocolTest, CreateLobbyResponse) {
    LobbyData l;
    l.id = 10;
    l.setPlayerName(0, "Host");

    Payload p = ProtocolBuilder::createLobbyResponse(true, l);
    p.getCommand(); // Avance curseur
    auto [ok, data] = ProtocolReader::readCreateLobbyResponse(p);

    EXPECT_TRUE(ok);
    EXPECT_EQ(data.id, 10);
    EXPECT_STREQ(data.playerNames[0], "Host");

    Payload pFail = ProtocolBuilder::createLobbyResponse(false);
    pFail.getCommand(); // Avance curseur
    auto [okFail, _] = ProtocolReader::readCreateLobbyResponse(pFail);
    EXPECT_FALSE(okFail);
}

TEST(LobbyProtocolTest, JoinLobby) {
    Payload req = ProtocolBuilder::joinLobby(3, "Player2");
    req.readPos = 1;
    EXPECT_EQ(req.readU8(), 3);
    EXPECT_EQ(req.readString(), "Player2");

    Payload res = ProtocolBuilder::joinLobbyResponse(true);
    res.getCommand(); // Avance curseur
    EXPECT_TRUE(ProtocolReader::readJoinLobbyResponse(res));
}

TEST(LobbyProtocolTest, GameStart) {
    Payload p = ProtocolBuilder::gameStart(1234, 5);
    p.getCommand(); // Avance curseur
    auto data = ProtocolReader::readGameStart(p);

    EXPECT_EQ(data.udpPort, 1234);
    EXPECT_EQ(data.levelId, 5);
}

TEST(LobbyProtocolTest, ChatProtocol) {
    Payload req = ProtocolBuilder::sendChat("Hello");
    req.getCommand();
    EXPECT_EQ(ProtocolReader::readChatRequest(req), "Hello");

    Payload bcast = ProtocolBuilder::broadcastChat("Alice", "Hi Bob");
    bcast.getCommand();
    auto [name, msg] = ProtocolReader::readChatBroadcast(bcast);
    EXPECT_EQ(name, "Alice");
    EXPECT_EQ(msg, "Hi Bob");
}

TEST(LobbyProtocolTest, PayloadUnderflowChecks) {
    Payload p;
    p.data.push_back(0x01);
    p.readPos = 1;
    EXPECT_THROW(p.readU16(), std::runtime_error);
    EXPECT_THROW(p.readString(), std::runtime_error);
}

TEST(LobbyProtocolTest, LobbyDataSafety) {
    LobbyData l;
    std::string longName(50, 'A');
    l.setPlayerName(0, longName);
    EXPECT_EQ(std::strlen(l.playerNames[0]), 31);
}