/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_BombUpdate - Implementation
*/

#include "Sys_BombUpdate.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../Components/Comp_Bomb.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"

namespace bomberman {
namespace system {

BombUpdate::BombUpdate(ServerContext &context) : _context(context) {}

void BombUpdate::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &bombs = registry.get_components<component::Bomb>();
    auto &players = registry.get_components<component::BombermanPlayer>();

    for (size_t i = 0; i < bombs.size(); ++i) {
        if (!bombs[i].has_value())
            continue;

        auto &bomb = bombs[i].value();
        if (bomb.exploded)
            continue;

        bomb.fuseTimer -= _context.deltaTime;
        if (bomb.fuseTimer <= 0) {
            bomb.exploded = true;

            // Calculate explosion ranges
            uint8_t rangeUp = calculateRange(bomb.gridX, bomb.gridY, 0, -1);
            uint8_t rangeDown = calculateRange(bomb.gridX, bomb.gridY, 0, 1);
            uint8_t rangeLeft = calculateRange(bomb.gridX, bomb.gridY, -1, 0);
            uint8_t rangeRight = calculateRange(bomb.gridX, bomb.gridY, 1, 0);

            // Request explosion
            BombExplodeRequest req;
            req.bombId = bomb.bombId;
            req.gridX = bomb.gridX;
            req.gridY = bomb.gridY;
            req.rangeUp = rangeUp;
            req.rangeDown = rangeDown;
            req.rangeLeft = rangeLeft;
            req.rangeRight = rangeRight;
            _context.bombExplodeRequests.push_back(req);

            // Decrement player's active bombs
            for (size_t j = 0; j < players.size(); ++j) {
                if (!players[j].has_value())
                    continue;
                auto &player = players[j].value();
                if (player.playerId == bomb.ownerId && player.activeBombs > 0) {
                    player.activeBombs--;
                    break;
                }
            }

            // Mark for destruction
            _context.entitiesToDestroy.push_back(i);
        }
    }
}

uint8_t BombUpdate::calculateRange(uint8_t startX, uint8_t startY, int8_t dirX, int8_t dirY) {
    uint8_t range = 0;
    int x = startX + dirX;
    int y = startY + dirY;

    while (x >= 0 && x < network::bomberman::MAP_WIDTH &&
           y >= 0 && y < network::bomberman::MAP_HEIGHT &&
           range < network::bomberman::MAX_EXPLOSION_RANGE) {

        auto cell = _context.map[x][y];
        if (cell == network::bomberman::CellType::WALL_INDESTRUCTIBLE) {
            break;
        }
        range++;
        if (cell == network::bomberman::CellType::WALL_DESTRUCTIBLE) {
            break;
        }
        x += dirX;
        y += dirY;
    }
    return range;
}

} // namespace system
} // namespace bomberman
