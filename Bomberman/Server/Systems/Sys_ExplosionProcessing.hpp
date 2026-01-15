/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_ExplosionProcessing - Process explosions, damage players, destroy walls
*/

#ifndef SYS_EXPLOSION_PROCESSING_HPP_
#define SYS_EXPLOSION_PROCESSING_HPP_

#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"
#include "../Components/Comp_Explosion.hpp"
#include "ServerContext.hpp"
#include <random>

namespace bomberman {
namespace system {

class ExplosionProcessing : public ISystem {
  public:
    explicit ExplosionProcessing(ServerContext &context) : _context(context) {}

    void tick_run(Registry &registry) override {
        if (_context.gameState != GameState::RUNNING)
            return;

        auto &explosions = registry.get_components<component::Explosion>();
        auto &players = registry.get_components<component::BombermanPlayer>();

        for (size_t i = 0; i < explosions.size(); ++i) {
            if (!explosions[i].has_value())
                continue;

            auto &explosion = explosions[i].value();

            // Apply damage once
            if (!explosion.damageApplied) {
                explosion.damageApplied = true;
                applyExplosionDamage(explosion, players);
                destroyWalls(explosion);
            }

            // Update timer
            explosion.duration -= _context.deltaTime;
            if (explosion.duration <= 0) {
                _context.entitiesToDestroy.push_back(i);
            }
        }
    }

  private:
    void applyExplosionDamage(const component::Explosion &explosion,
                              SparseArray<component::BombermanPlayer> &players) {
        // Check center
        checkPlayerDamage(explosion.gridX, explosion.gridY, players);

        // Check up
        for (uint8_t j = 1; j <= explosion.rangeUp; ++j) {
            checkPlayerDamage(explosion.gridX, explosion.gridY - j, players);
        }
        // Check down
        for (uint8_t j = 1; j <= explosion.rangeDown; ++j) {
            checkPlayerDamage(explosion.gridX, explosion.gridY + j, players);
        }
        // Check left
        for (uint8_t j = 1; j <= explosion.rangeLeft; ++j) {
            checkPlayerDamage(explosion.gridX - j, explosion.gridY, players);
        }
        // Check right
        for (uint8_t j = 1; j <= explosion.rangeRight; ++j) {
            checkPlayerDamage(explosion.gridX + j, explosion.gridY, players);
        }
    }

    void checkPlayerDamage(uint8_t x, uint8_t y,
                           SparseArray<component::BombermanPlayer> &players) {
        for (size_t i = 0; i < players.size(); ++i) {
            if (!players[i].has_value())
                continue;
            auto &player = players[i].value();
            if (!player.isAlive)
                continue;
            // Skip if player has spawn invincibility
            if (player.invincibilityTime > 0)
                continue;
            if (player.gridX == x && player.gridY == y) {
                player.lives--;
                if (player.lives == 0) {
                    player.isAlive = false;
                    PlayerEliminatedRequest elimReq;
                    elimReq.playerId = player.playerId;
                    elimReq.killedBy = 0; // Could track who placed the bomb
                    _context.playerEliminatedRequests.push_back(elimReq);
                } else {
                    PlayerHitRequest hitReq;
                    hitReq.playerId = player.playerId;
                    hitReq.remainingLives = player.lives;
                    _context.playerHitRequests.push_back(hitReq);
                }
            }
        }
    }

    void destroyWalls(const component::Explosion &explosion) {
        // Check center (shouldn't be a wall but just in case)
        checkWallDestruction(explosion.gridX, explosion.gridY);

        // Check directions
        for (uint8_t j = 1; j <= explosion.rangeUp; ++j) {
            if (checkWallDestruction(explosion.gridX, explosion.gridY - j))
                break;
        }
        for (uint8_t j = 1; j <= explosion.rangeDown; ++j) {
            if (checkWallDestruction(explosion.gridX, explosion.gridY + j))
                break;
        }
        for (uint8_t j = 1; j <= explosion.rangeLeft; ++j) {
            if (checkWallDestruction(explosion.gridX - j, explosion.gridY))
                break;
        }
        for (uint8_t j = 1; j <= explosion.rangeRight; ++j) {
            if (checkWallDestruction(explosion.gridX + j, explosion.gridY))
                break;
        }
    }

    bool checkWallDestruction(uint8_t x, uint8_t y) {
        if (x >= network::bomberman::MAP_WIDTH || y >= network::bomberman::MAP_HEIGHT)
            return true;

        if (_context.map[x][y] == network::bomberman::CellType::WALL_DESTRUCTIBLE) {
            _context.map[x][y] = network::bomberman::CellType::EMPTY;

            // Random powerup spawn
            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_real_distribution<> dis(0.0, 1.0);
            bool hasPowerup = dis(gen) < 0.3f;

            if (hasPowerup) {
                _context.map[x][y] = network::bomberman::CellType::POWERUP;
                _context.powerupMap[x][y] = true;
                PowerupSpawnRequest req;
                req.gridX = x;
                req.gridY = y;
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

    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_EXPLOSION_PROCESSING_HPP_ */
