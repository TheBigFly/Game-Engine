#include "Sys_GameRules.hpp"
#include "../Lib/Ecs/Registry/Registry.hpp"

namespace rtype {
namespace system {

void GameRules::tick_run(Registry &registry) {
    if (!_context)
        return;

    if (_context->gameState != GameState::RUNNING)
        return;

    if (_context->levelComplete && !_context->hasEnemies()) {
        _context->victoryTriggered = true;
        _context->gameState = GameState::VICTORY;
        return;
    }

    if (_context->alivePlayerCount == 0 && _context->connectedPlayerCount > 0) {
        _context->defeatTriggered = true;
        _context->gameState = GameState::DEFEAT;
    }
}

} // namespace system
} // namespace rtype
