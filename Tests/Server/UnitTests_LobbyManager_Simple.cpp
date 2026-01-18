#include "../../R-type/Server/LobbyManager.hpp"
#include <gtest/gtest.h>

TEST(LobbyManagerTest, Instantiation) {
    server::LobbyManager lobbyManager;
    SUCCEED();
}