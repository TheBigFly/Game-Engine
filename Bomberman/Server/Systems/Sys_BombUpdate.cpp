/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_BombUpdate - Implementation
*/

#include "Sys_BombUpdate.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanBomb.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Components/Comp_Owner.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"

namespace bomberman {
namespace system {

BombUpdate::BombUpdate(ServerContext &context) : _context(context) {}

void BombUpdate::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    auto &bombs = registry.get_components<ecs::component::BombermanBomb>();
    auto &gridPositions = registry.get_components<ecs::component::GridPosition>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &owners = registry.get_components<ecs::component::Owner>();
    auto &lifetimes = registry.get_components<ecs::component::Lifetime>();
    auto &players = registry.get_components<ecs::component::BombermanPlayer>();
    auto &playerNetworkIds = registry.get_components<ecs::component::NetworkId>();

    for (size_t i = 0; i < bombs.size(); ++i) {
        if (!bombs[i].has_value())
            continue;
        if (i >= gridPositions.size() || !gridPositions[i].has_value())
            continue;
        if (i >= lifetimes.size() || !lifetimes[i].has_value())
            continue;

        auto &bomb = bombs[i].value();
        auto &gridPos = gridPositions[i].value();
        auto &lifetime = lifetimes[i].value();

        if (bomb.exploded)
            continue;

        // Update fuse timer using Lifetime component
        lifetime.elapsed += _context.deltaTime;
        if (lifetime.elapsed >= lifetime.duration) {
            bomb.exploded = true;

            // Get bomb ID and owner ID
            uint16_t bombId = (i < networkIds.size() && networkIds[i].has_value())
                                  ? static_cast<uint16_t>(networkIds[i]->id)
                                  : 0;
            uint8_t ownerId = (i < owners.size() && owners[i].has_value())
                                  ? static_cast<uint8_t>(owners[i]->networkId)
                                  : 0;

            // Calculate explosion ranges using the bomb's stored range
            uint8_t rangeUp = calculateRange(gridPos.x, gridPos.y, 0, -1, bomb.range);
            uint8_t rangeDown = calculateRange(gridPos.x, gridPos.y, 0, 1, bomb.range);
            uint8_t rangeLeft = calculateRange(gridPos.x, gridPos.y, -1, 0, bomb.range);
            uint8_t rangeRight = calculateRange(gridPos.x, gridPos.y, 1, 0, bomb.range);

            // Request explosion
            BombExplodeRequest req;
            req.bombId = bombId;
            req.gridX = gridPos.x;
            req.gridY = gridPos.y;
            req.rangeUp = rangeUp;
            req.rangeDown = rangeDown;
            req.rangeLeft = rangeLeft;
            req.rangeRight = rangeRight;
            _context.bombExplodeRequests.push_back(req);

            // Decrement player's active bombs
            for (size_t j = 0; j < players.size(); ++j) {
                if (!players[j].has_value())
                    continue;
                if (j >= playerNetworkIds.size() || !playerNetworkIds[j].has_value())
                    continue;

                auto &player = players[j].value();
                uint8_t playerId = static_cast<uint8_t>(playerNetworkIds[j]->id);

                if (playerId == ownerId && player.activeBombs > 0) {
                    player.activeBombs--;
                    break;
                }
            }

            // Mark for destruction
            _context.entitiesToDestroy.push_back(i);
        }
    }
}

uint8_t BombUpdate::calculateRange(uint8_t startX, uint8_t startY, int8_t dirX, int8_t dirY,
                                   uint8_t maxRange) {
    uint8_t range = 0;
    int x = startX + dirX;
    int y = startY + dirY;

    while (x >= 0 && x < network::bomberman::MAP_WIDTH && y >= 0 &&
           y < network::bomberman::MAP_HEIGHT && range < maxRange) {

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
