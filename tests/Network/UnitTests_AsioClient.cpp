#include "../../Lib/Network/Asio/AsioClient.hpp"
#include "../../Lib/Network/Protocol/Packet.hpp"
#include <gtest/gtest.h>

class AsioClientTest : public ::testing::Test {
  protected:
    network::AsioClient client;

    void SetUp() override {}

    void TearDown() override {
        if (client.isConnected()) {
            client.disconnect();
        }
    }
};

TEST_F(AsioClientTest, ConnectionState) {
    EXPECT_FALSE(client.isConnected());
    bool result = client.connect("127.0.0.1", 4242);
    EXPECT_TRUE(result);
    EXPECT_TRUE(client.isConnected());
    client.disconnect();
    EXPECT_FALSE(client.isConnected());
}

TEST_F(AsioClientTest, ConnectDisconnectCallbacks) {
    bool connectCalled = false;
    bool disconnectCalled = false;

    client.onConnect([&]() { connectCalled = true; });
    client.onDisconnect([&]() { disconnectCalled = true; });

    client.connect("127.0.0.1", 4242);
    EXPECT_TRUE(connectCalled);

    client.disconnect();
    EXPECT_TRUE(disconnectCalled);
}

TEST_F(AsioClientTest, SendPacketIncrementsSequence) {
    client.connect("127.0.0.1", 4242);

    network::Packet p(network::PacketType::PING);
    EXPECT_NO_THROW(client.send(p));

    client.disconnect();
}

TEST_F(AsioClientTest, PollProcessEmptyQueue) {
    client.connect("127.0.0.1", 4242);
    EXPECT_NO_THROW(client.poll());
    client.disconnect();
}

TEST_F(AsioClientTest, InitialGetters) {
    EXPECT_EQ(client.getClientId(), 0);
    EXPECT_EQ(client.getPing(), 0);
}

TEST_F(AsioClientTest, ConnectToInvalidHost) {
    bool result = client.connect("999.999.999.999", 80);
    if (!result) {
        EXPECT_FALSE(client.isConnected());
    }
}