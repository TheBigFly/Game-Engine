/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_GameRules - Check game end conditions
*/

#ifndef SYS_GAME_RULES_HPP_
#define SYS_GAME_RULES_HPP_

#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "../Components/Comp_BombermanPlayer.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class GameRules : public ISystem {
  public:
    explicit GameRules(ServerContext &context) : _context(context) {}

    void tick_run(Registry &registry) override {
        if (_context.gameState != GameState::RUNNING)
            return;

        auto &players = registry.get_components<component::BombermanPlayer>();

        // Update timer
        _context.remainingTime -= _context.deltaTime;
        if (_context.remainingTime <= 0) {
            _context.remainingTime = 0;
        }

        // Count alive players
        uint8_t aliveCount = 0;
        uint8_t lastAliveId = 0;
        uint8_t maxLives = 0;
        uint8_t maxLivesPlayerId = 0;
        uint8_t maxLivesCount = 0;

        for (size_t i = 0; i < players.size(); ++i) {
            if (!players[i].has_value())
                continue;
            auto &player = players[i].value();
            if (player.isAlive) {
                aliveCount++;
                lastAliveId = player.playerId;
                if (player.lives > maxLives) {
                    maxLives = player.lives;
                    maxLivesPlayerId = player.playerId;
                    maxLivesCount = 1;
                } else if (player.lives == maxLives) {
                    maxLivesCount++;
                }
            }
        }

        // Check win conditions
        if (aliveCount <= 1) {
            _context.gameEndRequested = true;
            _context.winnerId = lastAliveId;
            _context.winnerLives = maxLives;
            _context.isTimeoutWin = false;
            _context.isDraw = (aliveCount == 0);
            _context.gameState = GameState::ENDED;
        } else if (_context.remainingTime <= 0) {
            _context.gameEndRequested = true;
            _context.isTimeoutWin = true;
            if (maxLivesCount == 1) {
                _context.winnerId = maxLivesPlayerId;
                _context.winnerLives = maxLives;
                _context.isDraw = false;
            } else {
                _context.winnerId = 0;
                _context.winnerLives = 0;
                _context.isDraw = true;
            }
            _context.gameState = GameState::ENDED;
        }
    }

  private:
    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_GAME_RULES_HPP_ */
