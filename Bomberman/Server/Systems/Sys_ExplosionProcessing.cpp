/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_ExplosionProcessing - Implementation
*/

#include "Sys_ExplosionProcessing.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../GameConfig.hpp"
#include <random>

namespace bomberman {
namespace system {

ExplosionProcessing::ExplosionProcessing(ServerContext &context) : _context(context) {}

void ExplosionProcessing::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &explosions = registry.get_components<ecs::component::BombermanExplosion>();
    auto &gridPositions = registry.get_components<ecs::component::GridPosition>();
    auto &lifetimes = registry.get_components<ecs::component::Lifetime>();

    for (size_t i = 0; i < explosions.size(); ++i) {
        if (!explosions[i].has_value())
            continue;
        if (i >= gridPositions.size() || !gridPositions[i].has_value())
            continue;
        if (i >= lifetimes.size() || !lifetimes[i].has_value())
            continue;

        auto &explosion = explosions[i].value();
        auto &gridPos = gridPositions[i].value();
        auto &lifetime = lifetimes[i].value();

        // Apply damage once
        if (!explosion.damageApplied) {
            explosion.damageApplied = true;

            // Check center
            checkPlayerDamage(gridPos.x, gridPos.y, registry);
            checkWallDestruction(gridPos.x, gridPos.y);

            // Check up (use int to prevent underflow)
            for (int j = 1; j <= explosion.rangeUp; ++j) {
                int y = static_cast<int>(gridPos.y) - j;
                if (y < 0)
                    break;
                checkPlayerDamage(gridPos.x, static_cast<uint8_t>(y), registry);
                if (checkWallDestruction(gridPos.x, static_cast<uint8_t>(y)))
                    break;
            }
            // Check down
            for (int j = 1; j <= explosion.rangeDown; ++j) {
                int y = static_cast<int>(gridPos.y) + j;
                if (y >= config::MAP_HEIGHT)
                    break;
                checkPlayerDamage(gridPos.x, static_cast<uint8_t>(y), registry);
                if (checkWallDestruction(gridPos.x, static_cast<uint8_t>(y)))
                    break;
            }
            // Check left (use int to prevent underflow)
            for (int j = 1; j <= explosion.rangeLeft; ++j) {
                int x = static_cast<int>(gridPos.x) - j;
                if (x < 0)
                    break;
                checkPlayerDamage(static_cast<uint8_t>(x), gridPos.y, registry);
                if (checkWallDestruction(static_cast<uint8_t>(x), gridPos.y))
                    break;
            }
            // Check right
            for (int j = 1; j <= explosion.rangeRight; ++j) {
                int x = static_cast<int>(gridPos.x) + j;
                if (x >= config::MAP_WIDTH)
                    break;
                checkPlayerDamage(static_cast<uint8_t>(x), gridPos.y, registry);
                if (checkWallDestruction(static_cast<uint8_t>(x), gridPos.y))
                    break;
            }
        }

        // Update timer
        lifetime.elapsed += _context.deltaTime;
        if (lifetime.elapsed >= lifetime.duration) {
            _context.entitiesToDestroy.push_back(i);
        }
    }
}

void ExplosionProcessing::applyExplosionDamage(const ecs::component::BombermanExplosion &explosion,
                                               Registry &registry) {
    // This method is no longer used - damage is applied directly in tick_run
}

void ExplosionProcessing::checkPlayerDamage(uint8_t x, uint8_t y, Registry &registry) {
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
        if (i >= destructibles.size() || !destructibles[i].has_value())
            continue;
        if (i >= healths.size() || !healths[i].has_value())
            continue;
        if (i >= networkIds.size() || !networkIds[i].has_value())
            continue;

        auto &player = players[i].value();
        auto &gridPos = gridPositions[i].value();
        auto &destructible = destructibles[i].value();
        auto &health = healths[i].value();
        uint8_t playerId = static_cast<uint8_t>(networkIds[i]->id);

        if (!destructible.isAlive)
            continue;
        // Skip if player has spawn invincibility
        if (player.invincibilityTime > 0)
            continue;
        if (gridPos.x == x && gridPos.y == y) {
            health.current--;
            if (health.current <= 0) {
                destructible.isAlive = false;
                PlayerEliminatedRequest elimReq;
                elimReq.playerId = playerId;
                elimReq.killedBy = 0; // Could track who placed the bomb
                _context.playerEliminatedRequests.push_back(elimReq);
            } else {
                PlayerHitRequest hitReq;
                hitReq.playerId = playerId;
                hitReq.remainingLives = health.current;
                _context.playerHitRequests.push_back(hitReq);
            }
        }
    }
}

void ExplosionProcessing::destroyWalls(const ecs::component::BombermanExplosion &explosion) {
    // This method is no longer used - wall destruction is handled directly in tick_run
}

bool ExplosionProcessing::checkWallDestruction(uint8_t x, uint8_t y) {
    if (x >= config::MAP_WIDTH || y >= config::MAP_HEIGHT)
        return true;

    if (_context.map[x][y] == network::bomberman::CellType::WALL_DESTRUCTIBLE) {
        _context.map[x][y] = network::bomberman::CellType::EMPTY;

        // Random powerup spawn using context RNG (thread-safe per game instance)
        bool hasPowerup = _context.powerupChance(_context.rng) < config::POWERUP_DROP_CHANCE;

        if (hasPowerup) {
            _context.map[x][y] = network::bomberman::CellType::POWERUP;
            _context.powerupMap[x][y] = true;

            // Randomly select powerup type with weighted distribution
            // 20% EXTRA_BOMB, 50% EXTRA_RANGE, 30% DASH
            std::uniform_int_distribution<int> typeDist(0, 99);
            int roll = typeDist(_context.rng);
            uint8_t powerupType;
            if (roll < 40) {
                powerupType = 0; // EXTRA_BOMB (20%)
            } else if (roll >= 70) {
                powerupType = 1; // EXTRA_RANGE (50%)
            } else {
                powerupType = 2; // DASH (30%)
            }
            _context.powerupTypeMap[x][y] = powerupType;

            PowerupSpawnRequest req;
            req.gridX = x;
            req.gridY = y;
            req.powerupType = powerupType;
            _context.powerupSpawnRequests.push_back(req);
        }

        WallDestroyedRequest req;
        req.gridX = x;
        req.gridY = y;
        req.hasPowerup = hasPowerup;
        _context.wallDestroyedRequests.push_back(req);
        return true;
    }
    return false;
}

} // namespace system
} // namespace bomberman
