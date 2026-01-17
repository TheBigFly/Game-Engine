/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PlayerMovement - Implementation
*/

#include "Sys_PlayerMovement.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"
#include "../Components/Comp_Bomb.hpp"

namespace bomberman {
namespace system {

PlayerMovement::PlayerMovement(ServerContext &context) : _context(context) {}

void PlayerMovement::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &players = registry.get_components<component::BombermanPlayer>();
    auto &bombs = registry.get_components<component::Bomb>();

    for (size_t i = 0; i < players.size(); ++i) {
        if (!players[i].has_value())
            continue;

        auto &player = players[i].value();
        if (!player.isAlive)
            continue;

        // Update movement cooldown
        if (player.moveCooldown > 0) {
            player.moveCooldown -= _context.deltaTime;
        }

        // Update spawn invincibility
        if (player.invincibilityTime > 0) {
            player.invincibilityTime -= _context.deltaTime;
        }

        if (player.pendingDirX == 0 && player.pendingDirY == 0)
            continue;

        // Check if movement is on cooldown
        if (player.moveCooldown > 0) {
            player.pendingDirX = 0;
            player.pendingDirY = 0;
            continue;
        }

        int8_t newX = player.gridX + player.pendingDirX;
        int8_t newY = player.gridY + player.pendingDirY;

        // Bounds check
        if (newX < 0 || newX >= network::bomberman::MAP_WIDTH ||
            newY < 0 || newY >= network::bomberman::MAP_HEIGHT) {
            player.pendingDirX = 0;
            player.pendingDirY = 0;
            continue;
        }

        // Walkable check
        if (!_context.isWalkable(newX, newY)) {
            player.pendingDirX = 0;
            player.pendingDirY = 0;
            continue;
        }

        // Bomb collision check
        bool hasBomb = false;
        for (size_t j = 0; j < bombs.size(); ++j) {
            if (!bombs[j].has_value())
                continue;
            auto &bomb = bombs[j].value();
            if (bomb.gridX == newX && bomb.gridY == newY && !bomb.exploded) {
                hasBomb = true;
                break;
            }
        }

        if (hasBomb) {
            player.pendingDirX = 0;
            player.pendingDirY = 0;
            continue;
        }

        // Move player
        player.gridX = newX;
        player.gridY = newY;
        player.moveCooldown = component::BombermanPlayer::MOVE_COOLDOWN_TIME;

        // Request state update
        PlayerStateUpdate update;
        update.playerId = player.playerId;
        update.gridX = player.gridX;
        update.gridY = player.gridY;
        update.lives = player.lives;
        update.maxBombs = player.maxBombs;
        update.activeBombs = player.activeBombs;
        update.isAlive = player.isAlive;
        _context.playerStateUpdates.push_back(update);

        // Clear pending input
        player.pendingDirX = 0;
        player.pendingDirY = 0;
    }
}

} // namespace system
} // namespace bomberman
