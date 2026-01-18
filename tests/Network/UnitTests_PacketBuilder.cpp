#include <gtest/gtest.h>
#include "../../Lib/Network/Protocol/PacketBuilder.hpp"
#include "../../Lib/Network/Protocol/PayloadTypes.hpp"

using namespace network;

TEST(PacketBuilderTest, ConnectPacket) {
    std::string name = "PlayerOne";
    Packet p = PacketBuilder::connect(name);

    EXPECT_EQ(p.getType(), PacketType::CONNECT);

    payload::Connect data;
    p >> data;
    
    EXPECT_STREQ(data.playerName, "PlayerOne"); 
}

TEST(PacketBuilderTest, PlayerInputPacket) {
    Packet p = PacketBuilder::playerInput(1, 10, -5, true, false, 100);

    EXPECT_EQ(p.getType(), PacketType::PLAYER_INPUT);

    payload::PlayerInput data;
    p >> data;

    EXPECT_EQ(data.playerId, 1);
    EXPECT_EQ(data.moveX, 10);
    EXPECT_EQ(data.moveY, -5);
    EXPECT_EQ(data.shoot, true);
    EXPECT_EQ(data.sequence, 100);
}

TEST(PacketBuilderTest, EntitySpawnPacket) {
    Packet p = PacketBuilder::entitySpawn(50, payload::EntityType::ENEMY_BASIC, 200.0f, 300.0f);

    EXPECT_EQ(p.getType(), PacketType::ENTITY_SPAWN);

    payload::EntitySpawn data;
    p >> data;

    EXPECT_EQ(data.entityId, 50);
    EXPECT_EQ(data.type, payload::EntityType::ENEMY_BASIC);
    EXPECT_FLOAT_EQ(data.x, 200.0f);
    EXPECT_FLOAT_EQ(data.y, 300.0f);
}

TEST(PacketBuilderTest, ScoreUpdatePacket) {
    Packet p = PacketBuilder::scoreUpdate(2, 5000);

    EXPECT_EQ(p.getType(), PacketType::SCORE_UPDATE);

    payload::ScoreUpdate data;
    p >> data;

    EXPECT_EQ(data.playerId, 2);
    EXPECT_EQ(data.score, 5000);
}

TEST(PacketBuilderTest, PingPongPacket) {
    Packet ping = PacketBuilder::ping(1000);
    EXPECT_EQ(ping.getType(), PacketType::PING);
    payload::Ping pData;
    ping >> pData;
    EXPECT_EQ(pData.timestamp, 1000);

    Packet pong = PacketBuilder::pong(1000, 2000);
    EXPECT_EQ(pong.getType(), PacketType::PONG);
    payload::Pong pongData;
    pong >> pongData;
    EXPECT_EQ(pongData.originalTimestamp, 1000);
    EXPECT_EQ(pongData.serverTimestamp, 2000);
}

TEST(PacketBuilderTest, GameEndPacket) {
    Packet p = PacketBuilder::gameEnd(true, 9999, 120, 2, 100, 200, 0, 0);

    EXPECT_EQ(p.getType(), PacketType::GAME_END);

    payload::GameEnd data;
    p >> data;

    EXPECT_TRUE(data.victory);
    EXPECT_EQ(data.finalScore, 9999);
    EXPECT_EQ(data.playerCount, 2);
}