/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** GameConfig - Server-side game configuration constants
*/

#ifndef BOMBERMAN_GAME_CONFIG_HPP_
#define BOMBERMAN_GAME_CONFIG_HPP_

#include <cstdint>

namespace bomberman {
namespace config {

// Map Configuration
constexpr uint8_t MAP_WIDTH = 15;
constexpr uint8_t MAP_HEIGHT = 13;
constexpr float WALL_SPAWN_CHANCE = 0.4f;           // 40% chance for destructible wall (reduced)
constexpr uint8_t SPAWN_PROTECTION_DISTANCE = 2;    // Tiles around spawn kept clear

// Game Timing
constexpr uint32_t TICK_RATE = 60;
constexpr float TICK_INTERVAL = 1.0f / TICK_RATE;
constexpr uint16_t GAME_DURATION_SECONDS = 180;     // 3 minutes
constexpr float GRACE_PERIOD = 2.0f;                // No win check at start
constexpr float GAME_STATE_UPDATE_INTERVAL = 0.05f;  // Broadcast game state every 1s

// Player Configuration
constexpr uint8_t MAX_PLAYERS = 4;
constexpr uint8_t INITIAL_LIVES = 3;
constexpr uint8_t INITIAL_MAX_BOMBS = 1;
constexpr float MOVE_COOLDOWN = 0.15f;              // Time between moves (grid-based)
constexpr float SPAWN_INVINCIBILITY = 2.0f;         // Invincibility after spawn
constexpr float PLAYER_DISCONNECT_TIMEOUT = 30.0f;

// Player spawn positions (corners of the map)
struct SpawnPosition {
    uint8_t x;
    uint8_t y;
};

constexpr SpawnPosition PLAYER_SPAWNS[MAX_PLAYERS] = {
    {1, 1},                         // Top-left
    {MAP_WIDTH - 2, 1},             // Top-right
    {1, MAP_HEIGHT - 2},            // Bottom-left
    {MAP_WIDTH - 2, MAP_HEIGHT - 2} // Bottom-right
};

// Bomb Configuration
constexpr float BOMB_FUSE_TIME = 3.0f;              // Seconds before explosion
constexpr uint8_t BOMB_DEFAULT_RANGE = 1;           // Default explosion range (starts at 1)
constexpr uint8_t BOMB_MAX_RANGE = 15;              // Maximum explosion range
constexpr float EXPLOSION_DURATION = 0.5f;          // How long explosion stays

// Powerup Configuration
constexpr float POWERUP_DROP_CHANCE = 0.60f;        // 60% chance on wall destroy
constexpr uint8_t POWERUP_BOMB_INCREASE = 1;        // Extra bombs per powerup
constexpr uint8_t POWERUP_MAX_BOMBS = 5;            // Maximum bombs a player can have
constexpr uint8_t POWERUP_RANGE_INCREASE = 2;       // +2 range per powerup
constexpr uint8_t POWERUP_DASH_INCREASE = 1;        // +1 dash distance per powerup
constexpr uint8_t INITIAL_DASH_ON_PICKUP = 2;       // First dash powerup gives 2 tiles

// Dash Configuration
constexpr uint8_t INITIAL_DASH_RANGE = 0;           // No dash at start
constexpr uint8_t MAX_DASH_RANGE = 5;               // Max dash distance
constexpr float DASH_COOLDOWN = 1.0f;               // 1 second between dashes

// Input Validation
constexpr int8_t INPUT_DIR_MIN = -1;
constexpr int8_t INPUT_DIR_MAX = 1;

inline int8_t clampDirection(int8_t dir) {
    if (dir < INPUT_DIR_MIN) return INPUT_DIR_MIN;
    if (dir > INPUT_DIR_MAX) return INPUT_DIR_MAX;
    return dir;
}

} // namespace config
} // namespace bomberman

#endif /* !BOMBERMAN_GAME_CONFIG_HPP_ */
