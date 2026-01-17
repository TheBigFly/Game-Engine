/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_GameRules - Implementation
*/

#include "Sys_GameRules.hpp"
#include "../../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../../Lib/Ecs/Registry/Registry.hpp"
#include <iostream>

namespace bomberman {
namespace system {

GameRules::GameRules(ServerContext &context) : _context(context) {}

void GameRules::tick_run(Registry &registry) {
    if (_context.gameState != GameState::RUNNING)
        return;

    // Grace period at start - don't check win conditions
    _elapsedTime += _context.deltaTime;
    if (_elapsedTime < config::GRACE_PERIOD) {
        // Still update the timer but don't check win conditions
        _context.remainingTime -= _context.deltaTime;
        if (_context.remainingTime <= 0) {
            _context.remainingTime = 0;
        }
        return;
    }

    auto &players = registry.get_components<ecs::component::BombermanPlayer>();
    auto &networkIds = registry.get_components<ecs::component::NetworkId>();
    auto &healths = registry.get_components<ecs::component::Health>();
    auto &destructibles = registry.get_components<ecs::component::Destructible>();

    // Update timer
    _context.remainingTime -= _context.deltaTime;
    if (_context.remainingTime <= 0) {
        _context.remainingTime = 0;
    }

    // Count alive players
    uint8_t aliveCount = 0;
    uint8_t lastAliveId = 0;
    int maxLives = 0;
    uint8_t maxLivesPlayerId = 0;
    uint8_t maxLivesCount = 0;

    for (size_t i = 0; i < players.size(); ++i) {
        if (!players[i].has_value())
            continue;
        if (i >= networkIds.size() || !networkIds[i].has_value())
            continue;
        if (i >= destructibles.size() || !destructibles[i].has_value())
            continue;

        uint8_t playerId = static_cast<uint8_t>(networkIds[i]->id);
        bool isAlive = destructibles[i]->isAlive;
        int lives = (i < healths.size() && healths[i].has_value()) ? healths[i]->current : 0;

        if (isAlive) {
            aliveCount++;
            lastAliveId = playerId;
            if (lives > maxLives) {
                maxLives = lives;
                maxLivesPlayerId = playerId;
                maxLivesCount = 1;
            } else if (lives == maxLives) {
                maxLivesCount++;
            }
        }
    }

    // Check win conditions
    if (aliveCount <= 1) {
        std::cout << "[GameRules] Game ending - aliveCount=" << (int)aliveCount
                  << " lastAliveId=" << (int)lastAliveId << std::endl;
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

} // namespace system
} // namespace bomberman
