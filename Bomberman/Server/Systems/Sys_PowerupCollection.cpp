/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PowerupCollection - Implementation
*/

#include "Sys_PowerupCollection.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"

namespace bomberman {
namespace system {

PowerupCollection::PowerupCollection(ServerContext &context) : _context(context) {}

void PowerupCollection::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &players = registry.get_components<ecs::component::BombermanPlayer>();
    auto &gridPositions = registry.get_components<ecs::component::GridPosition>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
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

        uint8_t x = gridPos.x;
        uint8_t y = gridPos.y;

        if (_context.powerupMap[x][y]) {
            _context.powerupMap[x][y] = false;
            _context.map[x][y] = network::bomberman::CellType::EMPTY;

            // Increase max bombs (cap at 2)
            if (player.maxBombs < 2) {
                player.maxBombs++;
            }

            // Always notify about powerup collection (to remove from map)
            PowerupCollectedRequest req;
            req.playerId = playerId;
            req.gridX = x;
            req.gridY = y;
            req.newMaxBombs = player.maxBombs;
            _context.powerupCollectedRequests.push_back(req);
        }
    }
}

} // namespace system
} // namespace bomberman
