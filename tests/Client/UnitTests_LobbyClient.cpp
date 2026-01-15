#include <gtest/gtest.h>
#include "../../Client/LobbyClient.hpp"
#include "../../Lib/Network/Protocol/LobbyTypes.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"

class MockNetworkFactory : public network::INetworkFactory {
public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class TestableLobbyClient : public LobbyClient {
public:
    explicit TestableLobbyClient(network::INetworkFactory &f) : LobbyClient(f) {}

    void simulateReceive(const std::vector<uint8_t>& data) {
        this->onTcpReceive(data);
    }
    
    bool isConnectedMock = true;
    bool isConnected() const override { return isConnectedMock; }
    
    void send(const std::vector<uint8_t>&) override {}
};

class LobbyClientTest : public ::testing::Test {
protected:
    MockNetworkFactory factory;
    TestableLobbyClient client{factory};
};

TEST_F(LobbyClientTest, HandleConnectResponse) {
    auto packet = network::lobby::ProtocolBuilder::connectResponse(true);
    client.simulateReceive(packet.data);
}

TEST_F(LobbyClientTest, HandleLobbyList) {
    std::vector<network::lobby::LobbyData> lobbies;
    network::lobby::LobbyData l1;
    l1.id = 1;
    lobbies.push_back(l1);

    auto packet = network::lobby::ProtocolBuilder::lobbyList(lobbies);

    bool callbackCalled = false;
    client.onLobbyList([&](const auto& list) {
        callbackCalled = true;
        EXPECT_EQ(list.size(), 1);
        EXPECT_EQ(list[0].id, 1);
    });

    client.simulateReceive(packet.data);
    EXPECT_TRUE(callbackCalled);
}

TEST_F(LobbyClientTest, HandleCreateLobbyResponse) {
    network::lobby::LobbyData newLobby;
    newLobby.id = 42;
    auto packet = network::lobby::ProtocolBuilder::createLobbyResponse(true, newLobby);

    client.setPlayerName("Player1");
    client.simulateReceive(packet.data);
}

TEST_F(LobbyClientTest, HandleJoinLobbyResponse) {
    auto packet = network::lobby::ProtocolBuilder::joinLobbyResponse(true);
    
    testing::internal::CaptureStdout();
    client.simulateReceive(packet.data);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Successfully joined") != std::string::npos);
}

TEST_F(LobbyClientTest, HandleLeaveLobbyResponse) {
    auto packet = network::lobby::ProtocolBuilder::leaveLobbyResponse(true);
    
    testing::internal::CaptureStdout();
    client.simulateReceive(packet.data);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Successfully left") != std::string::npos);
}

TEST_F(LobbyClientTest, HandleDeleteLobbyResponse) {
    auto packet = network::lobby::ProtocolBuilder::deleteLobbyResponse(true);
    
    bool callbackCalled = false;
    client.onLobbyDeleted([&]() {
        callbackCalled = true;
    });

    client.simulateReceive(packet.data);
    EXPECT_TRUE(callbackCalled);
}

TEST_F(LobbyClientTest, HandleGameEnd) {
    auto packet = network::lobby::ProtocolBuilder::gameEnd(network::lobby::GameResult::VICTORY);
    
    testing::internal::CaptureStdout();
    client.simulateReceive(packet.data);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("VICTORY") != std::string::npos);
}

TEST_F(LobbyClientTest, HandleLobbyChat) {
    auto packet = network::lobby::ProtocolBuilder::broadcastChat("Bob", "Salut !");
    
    bool callbackCalled = false;
    client.onLobbyChat([&](const std::string& name, const std::string& msg) {
        callbackCalled = true;
        EXPECT_EQ(name, "Bob");
        EXPECT_EQ(msg, "Salut !");
    });

    client.simulateReceive(packet.data);
    EXPECT_TRUE(callbackCalled);
}