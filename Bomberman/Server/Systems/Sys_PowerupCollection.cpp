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
#include "../GameConfig.hpp"
#include <iostream>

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

            // Get the stored powerup type
            auto powerupType =
                static_cast<network::bomberman::PowerupType>(_context.powerupTypeMap[x][y]);

            // Apply powerup based on type
            switch (powerupType) {
                case network::bomberman::PowerupType::EXTRA_BOMB:
                    if (player.maxBombs < config::POWERUP_MAX_BOMBS) {
                        player.maxBombs += config::POWERUP_BOMB_INCREASE;
                        if (player.maxBombs > config::POWERUP_MAX_BOMBS) {
                            player.maxBombs = config::POWERUP_MAX_BOMBS;
                        }
                    }
                    break;
                case network::bomberman::PowerupType::EXTRA_RANGE:
                    if (player.bombRange < config::BOMB_MAX_RANGE) {
                        player.bombRange += config::POWERUP_RANGE_INCREASE;
                        if (player.bombRange > config::BOMB_MAX_RANGE) {
                            player.bombRange = config::BOMB_MAX_RANGE;
                        }
                    }
                    break;
                case network::bomberman::PowerupType::DASH:
                    if (player.dashRange < config::MAX_DASH_RANGE) {
                        if (player.dashRange == 0) {
                            // First dash powerup gives 2 tiles
                            player.dashRange = config::INITIAL_DASH_ON_PICKUP;
                        } else {
                            // Subsequent pickups add +1
                            player.dashRange += config::POWERUP_DASH_INCREASE;
                        }
                        if (player.dashRange > config::MAX_DASH_RANGE) {
                            player.dashRange = config::MAX_DASH_RANGE;
                        }
                        std::cout << "[Powerup] Player " << (int)playerId
                                  << " got DASH! dashRange=" << (int)player.dashRange
                                  << " (press Shift to dash)" << std::endl;
                    }
                    break;
            }

            // Notify about powerup collection
            PowerupCollectedRequest req;
            req.playerId = playerId;
            req.gridX = x;
            req.gridY = y;
            req.powerupType = static_cast<uint8_t>(powerupType);
            req.newMaxBombs = player.maxBombs;
            req.newBombRange = player.bombRange;
            req.newDashRange = player.dashRange;
            _context.powerupCollectedRequests.push_back(req);
        }
    }
}

} // namespace system
} // namespace bomberman
