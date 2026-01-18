#include "../../Lib/Network/Asio/AsioClient.hpp"
#include "../../Lib/Network/Asio/AsioNetworkFactory.hpp"
#include "../../Lib/Network/Asio/AsioServer.hpp"
#include "../../Lib/Network/Asio/AsioTcpClient.hpp"
#include "../../Lib/Network/Asio/AsioTcpServer.hpp"
#include <gtest/gtest.h>
#include <typeinfo>

class AsioNetworkFactoryTest : public ::testing::Test {
  protected:
    network::AsioNetworkFactory factory;
};

TEST_F(AsioNetworkFactoryTest, CreateUdpClient) {
    auto client = factory.createClient();

    ASSERT_NE(client, nullptr);

    auto concrete = dynamic_cast<network::AsioClient *>(client.get());
    EXPECT_NE(concrete, nullptr);
}

TEST_F(AsioNetworkFactoryTest, CreateUdpServer) {
    auto server = factory.createServer();

    ASSERT_NE(server, nullptr);

    auto concrete = dynamic_cast<network::AsioServer *>(server.get());
    EXPECT_NE(concrete, nullptr);
}

TEST_F(AsioNetworkFactoryTest, CreateTcpClient) {
    auto tcpClient = factory.createTcpClient();

    ASSERT_NE(tcpClient, nullptr);

    auto concrete = dynamic_cast<network::AsioTcpClient *>(tcpClient.get());
    EXPECT_NE(concrete, nullptr);
}

TEST_F(AsioNetworkFactoryTest, CreateTcpServer) {
    auto tcpServer = factory.createTcpServer();

    ASSERT_NE(tcpServer, nullptr);

    auto concrete = dynamic_cast<network::AsioTcpServer *>(tcpServer.get());
    EXPECT_NE(concrete, nullptr);
}