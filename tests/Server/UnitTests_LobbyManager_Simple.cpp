#include <gtest/gtest.h>
#include "../../R-type/Server/LobbyManager.hpp"

TEST(LobbyManagerTest, Instantiation) {
    server::LobbyManager lobbyManager;
    SUCCEED();
}