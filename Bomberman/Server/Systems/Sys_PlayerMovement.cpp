/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PlayerMovement - Implementation
*/

#include "Sys_PlayerMovement.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../GameConfig.hpp"
#include <iostream>

namespace bomberman {
namespace system {

PlayerMovement::PlayerMovement(ServerContext &context) : _context(context) {}

void PlayerMovement::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &players = registry.get_components<ecs::component::BombermanPlayer>();
    auto &gridPositions = registry.get_components<ecs::component::GridPosition>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &healths = registry.get_components<ecs::component::Health>();
    auto &destructibles = registry.get_components<ecs::component::Destructible>();

    for (size_t i = 0; i < players.size(); ++i) {
        if (!players[i].has_value())
            continue;
        if (i >= gridPositions.size() || !gridPositions[i].has_value())
            continue;
        if (i >= networkIds.size() || !networkIds[i].has_value())
            continue;
        if (i >= destructibles.size() || !destructibles[i].has_value())
            continue;

        auto &player = players[i].value();
        auto &gridPos = gridPositions[i].value();
        uint8_t playerId = static_cast<uint8_t>(networkIds[i]->id);

        if (!destructibles[i]->isAlive)
            continue;

        // Update movement cooldown
        if (player.moveCooldown > 0) {
            player.moveCooldown -= _context.deltaTime;
        }

        // Update dash cooldown
        if (player.dashCooldown > 0) {
            player.dashCooldown -= _context.deltaTime;
        }

        // Update spawn invincibility
        if (player.invincibilityTime > 0) {
            player.invincibilityTime -= _context.deltaTime;
        }

        // Get pending input from PlayerData
        PlayerData *playerData = _context.getPlayerByPlayerId(playerId);
        if (!playerData)
            continue;

        if (playerData->pendingDirX == 0 && playerData->pendingDirY == 0) {
            playerData->pendingDash = false;
            continue;
        }

        // Check if movement is on cooldown
        if (player.moveCooldown > 0) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            playerData->pendingDash = false;
            continue;
        }

        // Calculate movement distance (1 for normal, dashRange for dash)
        uint8_t moveDistance = 1;
        bool isDashing = false;
        if (playerData->pendingDash && player.dashRange > 0 && player.dashCooldown <= 0) {
            moveDistance = player.dashRange;
            isDashing = true;
            std::cout << "[Dash] Player " << (int)playerId << " dashing " << (int)moveDistance
                      << " tiles! (dashRange=" << (int)player.dashRange << ")" << std::endl;
        }

        // Find how far we can actually move (check each tile in path)
        int8_t dirX = playerData->pendingDirX;
        int8_t dirY = playerData->pendingDirY;
        int8_t finalX = gridPos.x;
        int8_t finalY = gridPos.y;

        for (uint8_t step = 1; step <= moveDistance; ++step) {
            int8_t checkX = gridPos.x + dirX * step;
            int8_t checkY = gridPos.y + dirY * step;

            // Bounds check
            if (checkX < 0 || checkX >= config::MAP_WIDTH ||
                checkY < 0 || checkY >= config::MAP_HEIGHT) {
                break;
            }

            // Walkable check
            if (!_context.isWalkable(checkX, checkY)) {
                break;
            }

            // This tile is valid, update final position
            finalX = checkX;
            finalY = checkY;
        }

        // If we couldn't move at all, clear input and continue
        if (finalX == gridPos.x && finalY == gridPos.y) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            playerData->pendingDash = false;
            continue;
        }

        // Move player
        gridPos.x = finalX;
        gridPos.y = finalY;
        player.moveCooldown = config::MOVE_COOLDOWN;

        // Apply dash cooldown if we dashed
        if (isDashing) {
            player.dashCooldown = config::DASH_COOLDOWN;
        }

        // Request state update
        PlayerStateUpdate update;
        update.playerId = playerId;
        update.gridX = gridPos.x;
        update.gridY = gridPos.y;
        update.lives = (i < healths.size() && healths[i].has_value()) ? healths[i]->current : 0;
        update.maxBombs = player.maxBombs;
        update.activeBombs = player.activeBombs;
        update.isAlive = destructibles[i]->isAlive;
        update.bombRange = player.bombRange;
        update.dashRange = player.dashRange;
        _context.playerStateUpdates.push_back(update);

        // Clear pending input
        playerData->pendingDirX = 0;
        playerData->pendingDirY = 0;
        playerData->pendingDash = false;
    }
}

} // namespace system
} // namespace bomberman
