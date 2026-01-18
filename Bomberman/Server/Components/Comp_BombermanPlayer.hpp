/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Comp_BombermanPlayer - Player component for Bomberman server
*/

#ifndef COMP_BOMBERMAN_PLAYER_HPP_
#define COMP_BOMBERMAN_PLAYER_HPP_

#include "../../../Lib/Network/Interface/IServer.hpp"
#include <chrono>
#include <cstdint>
#include <string>

namespace bomberman {
namespace component {

struct BombermanPlayer {
    network::ClientId clientId = 0;
    uint8_t playerId = 0;
    std::string name;
    uint8_t gridX = 0;
    uint8_t gridY = 0;
    uint8_t lives = 3;
    uint8_t maxBombs = 1;
    uint8_t activeBombs = 0;
    bool isAlive = true;
    std::chrono::steady_clock::time_point lastActivity;
    uint32_t lastInputSequence = 0;

    // Pending input
    int8_t pendingDirX = 0;
    int8_t pendingDirY = 0;
    bool pendingPlaceBomb = false;

    // Movement cooldown (time until next move allowed)
    float moveCooldown = 0.0f;
    static constexpr float MOVE_COOLDOWN_TIME = 0.15f; // 150ms between moves

    // Spawn invincibility
    float invincibilityTime = 2.0f; // 2 seconds of spawn protection
};

} // namespace component
} // namespace bomberman

#endif /* !COMP_BOMBERMAN_PLAYER_HPP_ */
