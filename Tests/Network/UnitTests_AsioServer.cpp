#include "../../Lib/Network/Asio/AsioServer.hpp"
#include "../../Lib/Network/Protocol/Packet.hpp"
#include <chrono>
#include <gtest/gtest.h>
#include <thread>

class AsioServerTest : public ::testing::Test {
  protected:
    network::AsioServer server;

    void TearDown() override {
        if (server.isRunning()) {
            server.stop();
        }
    }
};

TEST_F(AsioServerTest, StartStopServer) {
    EXPECT_FALSE(server.isRunning());
    bool result = server.start(0);
    EXPECT_TRUE(result);
    EXPECT_TRUE(server.isRunning());

    server.stop();
    EXPECT_FALSE(server.isRunning());
}

TEST_F(AsioServerTest, ClientManagementLogic) {
    server.start(0);
    EXPECT_EQ(server.getClientCount(), 0);
    EXPECT_TRUE(server.getConnectedClients().empty());
    EXPECT_NO_THROW(server.kick(999));

    server.stop();
}

TEST_F(AsioServerTest, BroadcastSafety) {
    server.start(0);
    network::Packet p(network::PacketType::PING);
    EXPECT_NO_THROW(server.broadcast(p));
    EXPECT_NO_THROW(server.broadcastExcept(1, p));

    server.stop();
}

TEST_F(AsioServerTest, CallbackRegistration) {
    bool errorOccurred = false;
    server.onError([&](const std::string &err) { errorOccurred = true; });
    server.start(12345);
    network::AsioServer secondServer;
    secondServer.onError([&](const std::string &err) { errorOccurred = true; });
    secondServer.start(12345);

    EXPECT_TRUE(errorOccurred);

    server.stop();
    secondServer.stop();
}

TEST_F(AsioServerTest, PollFunctionality) {
    server.start(0);
    auto start = std::chrono::steady_clock::now();
    server.poll();
    auto end = std::chrono::steady_clock::now();
    EXPECT_LT(std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count(), 100);

    server.stop();
}

TEST_F(AsioServerTest, ServerGetters) {
    server.start(0);
    EXPECT_FALSE(server.isClientConnected(1));
    EXPECT_EQ(server.getClientCount(), 0);
    server.stop();
}