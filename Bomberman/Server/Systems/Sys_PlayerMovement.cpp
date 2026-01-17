/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PlayerMovement - Implementation
*/

#include "Sys_PlayerMovement.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanBomb.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../GameConfig.hpp"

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
    auto &bombs = registry.get_components<ecs::component::BombermanBomb>();
    auto &bombGridPositions = registry.get_components<ecs::component::GridPosition>();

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

        // Update spawn invincibility
        if (player.invincibilityTime > 0) {
            player.invincibilityTime -= _context.deltaTime;
        }

        // Get pending input from PlayerData
        PlayerData *playerData = _context.getPlayerByPlayerId(playerId);
        if (!playerData)
            continue;

        if (playerData->pendingDirX == 0 && playerData->pendingDirY == 0)
            continue;

        // Check if movement is on cooldown
        if (player.moveCooldown > 0) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            continue;
        }

        int8_t newX = gridPos.x + playerData->pendingDirX;
        int8_t newY = gridPos.y + playerData->pendingDirY;

        // Bounds check
        if (newX < 0 || newX >= config::MAP_WIDTH ||
            newY < 0 || newY >= config::MAP_HEIGHT) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            continue;
        }

        // Walkable check
        if (!_context.isWalkable(newX, newY)) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            continue;
        }

        // Bomb collision check
        bool hasBomb = false;
        for (size_t j = 0; j < bombs.size(); ++j) {
            if (!bombs[j].has_value())
                continue;
            if (j >= bombGridPositions.size() || !bombGridPositions[j].has_value())
                continue;
            auto &bomb = bombs[j].value();
            auto &bombPos = bombGridPositions[j].value();
            if (bombPos.x == newX && bombPos.y == newY && !bomb.exploded) {
                hasBomb = true;
                break;
            }
        }

        if (hasBomb) {
            playerData->pendingDirX = 0;
            playerData->pendingDirY = 0;
            continue;
        }

        // Move player
        gridPos.x = newX;
        gridPos.y = newY;
        player.moveCooldown = config::MOVE_COOLDOWN;

        // Request state update
        PlayerStateUpdate update;
        update.playerId = playerId;
        update.gridX = gridPos.x;
        update.gridY = gridPos.y;
        update.lives = (i < healths.size() && healths[i].has_value()) ? healths[i]->current : 0;
        update.maxBombs = player.maxBombs;
        update.activeBombs = player.activeBombs;
        update.isAlive = destructibles[i]->isAlive;
        _context.playerStateUpdates.push_back(update);

        // Clear pending input
        playerData->pendingDirX = 0;
        playerData->pendingDirY = 0;
    }
}

} // namespace system
} // namespace bomberman
