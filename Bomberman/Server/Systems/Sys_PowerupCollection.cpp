/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PowerupCollection - Implementation
*/

#include "Sys_PowerupCollection.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"

namespace bomberman {
namespace system {

PowerupCollection::PowerupCollection(ServerContext &context) : _context(context) {}

void PowerupCollection::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &players = registry.get_components<component::BombermanPlayer>();

    for (size_t i = 0; i < players.size(); ++i) {
        if (!players[i].has_value())
            continue;

        auto &player = players[i].value();
        if (!player.isAlive)
            continue;

        uint8_t x = player.gridX;
        uint8_t y = player.gridY;

        if (_context.powerupMap[x][y]) {
            _context.powerupMap[x][y] = false;
            _context.map[x][y] = network::bomberman::CellType::EMPTY;

            // Increase max bombs (cap at 2)
            if (player.maxBombs < 2) {
                player.maxBombs++;
            }

            // Always notify about powerup collection (to remove from map)
            PowerupCollectedRequest req;
            req.playerId = player.playerId;
            req.gridX = x;
            req.gridY = y;
            req.newMaxBombs = player.maxBombs;
            _context.powerupCollectedRequests.push_back(req);
        }
    }
}

} // namespace system
} // namespace bomberman
