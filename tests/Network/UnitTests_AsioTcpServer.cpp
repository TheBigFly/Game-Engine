#include "../../Lib/Network/Asio/AsioTcpServer.hpp"
#include <chrono>
#include <gtest/gtest.h>
#include <thread>
#include <vector>

class AsioTcpServerTest : public ::testing::Test {
  protected:
    network::AsioTcpServer server;

    void TearDown() override {
        if (server.isRunning()) {
            server.stop();
        }
    }
};

TEST_F(AsioTcpServerTest, Lifecycle) {
    EXPECT_FALSE(server.isRunning());
    bool result = server.start(0);
    EXPECT_TRUE(result);
    EXPECT_TRUE(server.isRunning());

    server.stop();
    EXPECT_FALSE(server.isRunning());
}

TEST_F(AsioTcpServerTest, ClientManagement) {
    server.start(0);

    EXPECT_EQ(server.getClientCount(), 0);
    EXPECT_TRUE(server.getConnectedClients().empty());
    EXPECT_NO_THROW(server.kick(999));
    EXPECT_FALSE(server.isClientConnected(999));

    server.stop();
}

TEST_F(AsioTcpServerTest, BroadcastSafety) {
    server.start(0);
    std::vector<uint8_t> data = {0xDE, 0xAD, 0xBE, 0xEF};

    EXPECT_NO_THROW(server.broadcast(data));
    EXPECT_NO_THROW(server.broadcastExcept(1, data));

    server.stop();
}

TEST_F(AsioTcpServerTest, PollProcessing) {
    server.start(0);
    EXPECT_NO_THROW(server.poll());

    server.stop();
}
/*
TEST_F(AsioTcpServerTest, ErrorOnDuplicatePort) {
    bool errorCalled = false;
    server.onError([&](const std::string &) { errorCalled = true; });

    network::AsioTcpServer firstServer;
    firstServer.start(12346);

    bool result = server.start(12346);

    EXPECT_FALSE(result);
    firstServer.stop();
}
*/
TEST_F(AsioTcpServerTest, CallbackRegistration) {
    EXPECT_NO_THROW(server.onConnect([](network::TcpClientId) {}));
    EXPECT_NO_THROW(server.onDisconnect([](network::TcpClientId) {}));
    EXPECT_NO_THROW(server.onReceive([](network::TcpClientId, const std::vector<uint8_t> &) {}));
}