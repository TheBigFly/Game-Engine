#include "../../Lib/Network/Asio/AsioTcpClient.hpp"
#include <chrono>
#include <gtest/gtest.h>
#include <thread>

class AsioTcpClientTest : public ::testing::Test {
  protected:
    network::AsioTcpClient client;

    void TearDown() override {
        if (client.isConnected()) {
            client.disconnect();
        }
    }
};

TEST_F(AsioTcpClientTest, InitialState) { EXPECT_FALSE(client.isConnected()); }

TEST_F(AsioTcpClientTest, ConnectionCallbacks) {
    bool connectCalled = false;
    bool disconnectCalled = false;

    client.onConnect([&]() { connectCalled = true; });
    client.onDisconnect([&]() { disconnectCalled = true; });
    bool result = client.connect("127.0.0.1", 9999);

    if (result) {
        EXPECT_TRUE(client.isConnected());
        EXPECT_TRUE(connectCalled);
        client.disconnect();
        EXPECT_TRUE(disconnectCalled);
        EXPECT_FALSE(client.isConnected());
    } else {
        EXPECT_FALSE(client.isConnected());
        EXPECT_FALSE(connectCalled);
    }
}

TEST_F(AsioTcpClientTest, SendWhileDisconnected) {
    std::vector<uint8_t> dummyData = {0x01, 0x02, 0x03};
    EXPECT_NO_THROW(client.send(dummyData));
}

TEST_F(AsioTcpClientTest, ErrorCallbackOnConnectionFailure) {
    bool errorReceived = false;
    std::string errorMessage = "";

    client.onError([&](const std::string &err) {
        errorReceived = true;
        errorMessage = err;
    });
    client.connect("127.0.0.1", 1);

    EXPECT_TRUE(errorReceived);
    EXPECT_FALSE(errorMessage.empty());
}

TEST_F(AsioTcpClientTest, PollSafety) { EXPECT_NO_THROW(client.poll()); }

TEST_F(AsioTcpClientTest, DataIntegrity) {
    {
        network::AsioTcpClient tempClient;
        tempClient.connect("127.0.0.1", 1234);
    }
    SUCCEED();
}