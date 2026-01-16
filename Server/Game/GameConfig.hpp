#ifndef GAME_CONFIG_HPP
#define GAME_CONFIG_HPP

#include <cstdint>

namespace rtype {
namespace config {

constexpr float SCREEN_WIDTH = 800.0f;
constexpr float SCREEN_HEIGHT = 600.0f;

constexpr uint32_t TICK_RATE = 60;
constexpr float TICK_INTERVAL = 1.0f / TICK_RATE;

constexpr float PLAYER_SPEED = 200.0f;
constexpr float PLAYER_SPAWN_X = 100.0f;
constexpr float PLAYER_SPAWN_Y_START = 150.0f;
constexpr float PLAYER_SPAWN_Y_OFFSET = 100.0f;
constexpr int32_t PLAYER_MAX_HEALTH = 100;
constexpr float PLAYER_WIDTH = 32.0 * ((SCREEN_WIDTH * 0.05f) / 32.0);
constexpr float PLAYER_HEIGHT = 12.0 * ((SCREEN_WIDTH * 0.05f) / 32.0);
constexpr float PLAYER_FIRE_COOLDOWN = 0.25f;

constexpr float POD_SPEED = 200.0f;
constexpr float POD_SPAWN_X = 100.0f;
constexpr float POD_SPAWN_Y_START = 150.0f;
constexpr float POD_SPAWN_Y_OFFSET = 100.0f;
constexpr int32_t POD_MAX_HEALTH = 50;
constexpr float POD_WIDTH = 32.0 * ((SCREEN_WIDTH * 0.05f) / 32.0);
constexpr float POD_HEIGHT = 12.0 * ((SCREEN_WIDTH * 0.05f) / 32.0);
constexpr float POD_FIRE_COOLDOWN = 0.25f;
// add pod stats

constexpr float PLAYER_MISSILE_SPEED = 500.0f;
constexpr float PLAYER_MISSILE_WIDTH = 16.0f * ((SCREEN_WIDTH * 0.025f) / 16.0f);
constexpr float PLAYER_MISSILE_HEIGHT = 5.0f * ((SCREEN_WIDTH * 0.025f) / 16.0f);
constexpr int32_t PLAYER_MISSILE_DAMAGE = 25;
constexpr float PLAYER_MISSILE_LIFETIME = 3.0f;

constexpr float PLAYER_MISSILE2_SPEED = 500.0f;
constexpr float PLAYER_MISSILE2_WIDTH = 16.0f * ((SCREEN_WIDTH * 0.025f) / 16.0f);
constexpr float PLAYER_MISSILE2_HEIGHT = 5.0f * ((SCREEN_WIDTH * 0.025f) / 16.0f);
constexpr int32_t PLAYER_MISSILE2_DAMAGE = 25;
constexpr float PLAYER_MISSILE2_LIFETIME = 3.0f;

constexpr float MISSILE_SPEED = 500.0f;
constexpr float MISSILE_WIDTH = 50.0f * ((SCREEN_WIDTH * 0.025f) / 50.0f);
constexpr float MISSILE_HEIGHT = 5.0f * ((SCREEN_WIDTH * 0.025f) / 50.0f);
constexpr int32_t MISSILE_DAMAGE = 25;
constexpr float MISSILE_LIFETIME = 3.0f;

constexpr float ENEMY_SPAWN_X = SCREEN_WIDTH + 50.0f;
constexpr float ENEMY_BASIC_SPEED = -100.0f;
constexpr float ENEMY_FAST_SPEED = -200.0f;
constexpr float ENEMY_TANK_SPEED = -50.0f;
constexpr float ENEMY_SHOOTER_SPEED = -80.0f;

constexpr int32_t ENEMY_BASIC_HEALTH = 50;
constexpr int32_t ENEMY_FAST_HEALTH = 25;
constexpr int32_t ENEMY_TANK_HEALTH = 150;
constexpr int32_t ENEMY_SHOOTER_HEALTH = 75;
constexpr int32_t ENEMY_BOSS_HEALTH = 1000;

constexpr float ENEMY_FAST_WIDTH = 32.0f * ((SCREEN_WIDTH * 0.05f) / 32.0f);
constexpr float ENEMY_FAST_HEIGHT = 30.0f * ((SCREEN_WIDTH * 0.05f) / 32.0f);
constexpr float ENEMY_BASIC_WIDTH = 22.0f * ((SCREEN_WIDTH * 0.05f) / 22.0f);
constexpr float ENEMY_BASIC_HEIGHT = 22.0f * ((SCREEN_WIDTH * 0.05f) / 22.0f);
constexpr float ENEMY_TANK_WIDTH = 30.0f * ((SCREEN_WIDTH * 0.1f) / 30.0f);
constexpr float ENEMY_TANK_HEIGHT = 32.0f * ((SCREEN_WIDTH * 0.1f) / 30.0f);
constexpr float ENEMY_BOSS_WIDTH = 155.0f * ((SCREEN_WIDTH * 0.2f) / 155.0f);
constexpr float ENEMY_BOSS_HEIGHT = 203.0f * ((SCREEN_WIDTH * 0.2f) / 155.0f);

constexpr float ENEMY_MISSILE_SPEED = -300.0f;
constexpr int32_t ENEMY_MISSILE_DAMAGE = 20;
constexpr float ENEMY_FIRE_COOLDOWN = 2.0f;

constexpr uint32_t SCORE_ENEMY_BASIC = 100;
constexpr uint32_t SCORE_ENEMY_FAST = 150;
constexpr uint32_t SCORE_ENEMY_TANK = 300;
constexpr uint32_t SCORE_ENEMY_SHOOTER = 200;
constexpr uint32_t SCORE_ENEMY_BOSS = 5000;

constexpr float WAVE_DELAY = 3.0f;
constexpr float SPAWN_INTERVAL = 0.5f;

constexpr float POWERUP_SPEED = -80.0f;
constexpr float POWERUP_WIDTH = 20.0f;
constexpr float POWERUP_HEIGHT = 20.0f;
constexpr int32_t POWERUP_HEALTH_AMOUNT = 30;
constexpr float POWERUP_DROP_CHANCE = 0.15f;

constexpr float BOUND_LEFT = -100.0f;
constexpr float BOUND_RIGHT = SCREEN_WIDTH + 100.0f;
constexpr float BOUND_TOP = -50.0f;
constexpr float BOUND_BOTTOM = SCREEN_HEIGHT + 50.0f;

constexpr float SCROLL_SPEED = -100.0f;
constexpr float OBSTACLE_SPEED = -100.0f;

constexpr float WALL_DEFAULT_WIDTH = 200.0f;
constexpr float WALL_DEFAULT_HEIGHT = 80.0f;
constexpr int32_t WALL_HEALTH = 9999;

constexpr float BLOCK_DEFAULT_WIDTH = 64.0f;
constexpr float BLOCK_DEFAULT_HEIGHT = 64.0f;
constexpr int32_t BLOCK_DEFAULT_HEALTH = 50;

constexpr float PLAYER_DISCONNECT_TIMEOUT = 30.0f;
constexpr uint8_t MAX_PLAYERS = 4;
} // namespace config
} // namespace rtype

#endif