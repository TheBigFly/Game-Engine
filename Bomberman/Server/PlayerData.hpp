/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** PlayerData - Server-side player tracking (NOT an ECS component)
*/

#ifndef BOMBERMAN_PLAYER_DATA_HPP_
#define BOMBERMAN_PLAYER_DATA_HPP_

#include "../../Lib/Network/Asio/AsioServer.hpp"
#include "GameConfig.hpp"
#include <chrono>
#include <cstdint>
#include <string>

namespace bomberman {

// Server-side player data (NOT an ECS component - like R-Type's PlayerData)
struct PlayerData {
    network::ClientId clientId;
    uint8_t playerId;
    std::string name;
    bool connected = true;
    std::chrono::steady_clock::time_point lastActivity;
    uint32_t lastInputSequence = 0;

    // Pending input (processed by systems)
    int8_t pendingDirX = 0;
    int8_t pendingDirY = 0;
    bool pendingPlaceBomb = false;
    bool pendingDash = false;

    // Timers
    float moveCooldown = 0.0f;
    float invincibilityTime = config::SPAWN_INVINCIBILITY;
};

} // namespace bomberman

#endif /* !BOMBERMAN_PLAYER_DATA_HPP_ */
