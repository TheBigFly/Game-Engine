/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PowerupCollection - Handle powerup collection by players
*/

#ifndef SYS_POWERUP_COLLECTION_HPP_
#define SYS_POWERUP_COLLECTION_HPP_

#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class PowerupCollection : public ISystem {
  public:
    explicit PowerupCollection(ServerContext &context) : _context(context) {}

    void tick_run(Registry &registry) override {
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

  private:
    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_POWERUP_COLLECTION_HPP_ */
