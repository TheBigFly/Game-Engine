#include <gtest/gtest.h>
#include <vector>
#include <string>
#include "../../Lib/Network/Protocol/Packet.hpp"

using namespace network;

class PacketTest : public ::testing::Test {
protected:
    void SetUp() override {
    }
};

TEST_F(PacketTest, ConstructorSetsCorrectDefaults) {
    Packet packet(PacketType::CONNECT);
    
    const auto& header = packet.getHeader();
    EXPECT_EQ(header.magic, PACKET_MAGIC);
    EXPECT_EQ(header.type, PacketType::CONNECT);
    EXPECT_EQ(header.payloadSize, 0);
    EXPECT_EQ(packet.getPayloadSize(), 0);
}

TEST_F(PacketTest, InsertionAndExtraction_BasicTypes) {
    Packet packet(PacketType::PLAYER_INPUT);
    
    int32_t valInt = 42;
    float valFloat = 3.14f;
    bool valBool = true;

    packet << valInt << valFloat << valBool;

    EXPECT_GT(packet.getPayloadSize(), 0);

    int32_t outInt;
    float outFloat;
    bool outBool;

    packet >> outInt >> outFloat >> outBool;

    EXPECT_EQ(outInt, 42);
    EXPECT_FLOAT_EQ(outFloat, 3.14f);
    EXPECT_EQ(outBool, true);
}

TEST_F(PacketTest, SerializationRoundTrip) {
    Packet original(PacketType::GAME_START);
    uint32_t seed = 123456789;
    original << seed;
    original.setSequence(10);
    original.setTimestamp(500);

    std::vector<uint8_t> buffer = original.serialize();

    Packet restored = Packet::deserialize(buffer);

    EXPECT_EQ(restored.getType(), PacketType::GAME_START);
    EXPECT_EQ(restored.getSequence(), 10);
    EXPECT_EQ(restored.getTimestamp(), 500);
    EXPECT_EQ(restored.getPayloadSize(), sizeof(uint32_t));

    uint32_t outSeed;
    restored >> outSeed;
    EXPECT_EQ(outSeed, seed);
}

TEST_F(PacketTest, DeserializeThrowsOnBadMagic) {
    Packet p(PacketType::PING);
    auto buffer = p.serialize();

    buffer[0] = 0x00; 

    EXPECT_THROW(Packet::deserialize(buffer), std::runtime_error);
}

TEST_F(PacketTest, DeserializeThrowsOnTruncatedBuffer) {
    Packet p(PacketType::PING);
    p << (uint32_t)100;
    auto buffer = p.serialize();

    buffer.resize(sizeof(PacketHeader) - 1);
    EXPECT_THROW(Packet::deserialize(buffer), std::runtime_error);

    buffer = p.serialize();
    buffer.pop_back(); 
    EXPECT_THROW(Packet::deserialize(buffer), std::runtime_error);
}

TEST_F(PacketTest, ReadOverflowThrows) {
    Packet p(PacketType::PING);
    int value = 10;
    p << value;

    int outValue;
    p >> outValue;

    EXPECT_THROW(p >> outValue, std::runtime_error);
}

TEST_F(PacketTest, ResetReadPosition) {
    Packet p(PacketType::PING);
    p << (int)123;

    int out;
    p >> out;
    EXPECT_TRUE(p.bytesRemaining() == 0);

    p.resetRead();
    EXPECT_EQ(p.bytesRemaining(), sizeof(int));
    
    p >> out;
    EXPECT_EQ(out, 123);
}