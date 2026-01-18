#include <gtest/gtest.h>
#include <vector>

namespace boost {
namespace asio {
class io_context {};
} // namespace asio
} // namespace boost

#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include "../../Lib/Network/Protocol/PacketBuilder.hpp"
#include "../../R-type/Client/GameClient.hpp"

class MockNetworkFactoryGC : public network::INetworkFactory {
  public:
    network::IClientPtr createClient() override { return nullptr; }
    network::IServerPtr createServer() override { return nullptr; }
    network::ITcpClientPtr createTcpClient() override { return nullptr; }
    network::ITcpServerPtr createTcpServer() override { return nullptr; }
};

class TestableGameClient : public GameClient {
  public:
    explicit TestableGameClient(network::INetworkFactory &f) : GameClient(f) {}

    void simulateReceive(const network::Packet &packet) { this->onUdpReceive(packet); }

    bool connect(const std::string &, uint16_t) override { return true; }
    void send(const network::Packet &) override {}
    Registry &getRegistryTest() { return this->getRegistry(); }
};

class GameClientTest : public ::testing::Test {
  protected:
    MockNetworkFactoryGC factory;
    TestableGameClient client{factory};
};

TEST_F(GameClientTest, HandleConnectAck) {
    auto packet = network::PacketBuilder::connectAck(1234);
    testing::internal::CaptureStdout();
    client.simulateReceive(packet);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("1234") != std::string::npos);
}

TEST_F(GameClientTest, HandleEntitySpawn) {
    auto spawnPkt = network::PacketBuilder::entitySpawn(10, network::payload::EntityType::PLAYER,
                                                        100, 100, 0, 0, 100);

    bool callbackCalled = false;
    client.onEntitySpawn([&](uint32_t id, network::payload::EntityType type, float x, float y) {
        callbackCalled = true;
    });

    client.simulateReceive(spawnPkt);
    EXPECT_TRUE(callbackCalled);
}

TEST_F(GameClientTest, HandleEntityHealth) {
    auto spawnPkt = network::PacketBuilder::entitySpawn(
        5, network::payload::EntityType::ENEMY_BASIC, 0, 0, 0, 0, 100);
    client.simulateReceive(spawnPkt);

    auto hpPkt = network::PacketBuilder::entityHealth(5, 50, 100);
    client.simulateReceive(hpPkt);

    auto &healths = client.getRegistryTest().get_components<ecs::component::Health>();
    bool foundHp = false;
    for (auto &h : healths) {
        if (h.has_value() && h->current == 50) {
            foundHp = true;
            break;
        }
    }
    EXPECT_TRUE(foundHp);
}

TEST_F(GameClientTest, ScoreAndGameEnd) {
    auto scorePkt = network::PacketBuilder::scoreUpdate(1, 500);
    client.simulateReceive(scorePkt);

    auto endPkt = network::PacketBuilder::gameEnd(true, 1000, 0, 1, 1000, 0, 0, 0);
    client.simulateReceive(endPkt);

    SUCCEED();
}