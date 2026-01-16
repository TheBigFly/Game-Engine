#include <gtest/gtest.h>
#include "../../Server/LobbyManager.hpp"

TEST(LobbyManagerTest, Instantiation) {
    server::LobbyManager lobbyManager;
    SUCCEED();
}