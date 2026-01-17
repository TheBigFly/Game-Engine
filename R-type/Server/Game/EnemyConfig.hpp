/*
** EPITECH PROJECT, 2025
** RType
** File description:
** EnemyConfig - Centralized enemy configuration
*/

#ifndef ENEMY_CONFIG_HPP
#define ENEMY_CONFIG_HPP

#include "Network/Protocol/PayloadTypes.hpp"
#include <string>
#include <unordered_map>

namespace rtype {

struct EntityConfig {
    float speed = 0.0f;
    int32_t health = 50;
    float width = 32.0f;
    float height = 32.0f;
    uint32_t score = 0;
    int32_t damage = 10;
    std::string behaviorType = "none";
    bool canShoot = false;
    float shootCooldown = 2.0f;
};

class EntityConfigRegistry {
  public:
    static EntityConfigRegistry &getInstance() {
        static EntityConfigRegistry instance;
        return instance;
    }

    const EntityConfig &getConfig(network::payload::EntityType type) const {
        auto it = _configs.find(type);
        if (it != _configs.end()) {
            return it->second;
        }
        return _defaultConfig;
    }

    bool hasConfig(network::payload::EntityType type) const {
        return _configs.find(type) != _configs.end();
    }

  private:
    EntityConfigRegistry() { initializeConfigs(); }

    void initializeConfigs() {
        using ET = network::payload::EntityType;

        _configs[ET::PLAYER] = {.speed = 200.0f,
                                .health = 100,
                                .width = 32.0f * 0.05f * 800.0f / 32.0f,
                                .height = 12.0f * 0.05f * 800.0f / 32.0f,
                                .score = 0,
                                .damage = 0,
                                .behaviorType = "player",
                                .canShoot = true,
                                .shootCooldown = 0.25f};

        _configs[ET::POD] = {.speed = 200.0f,
                             .health = 50,
                             .width = 24.0f * 0.05f * 800.0f / 24.0f,
                             .height = 12.0f * 0.05f * 800.0f / 24.0f,
                             .score = 0,
                             .damage = 0,
                             .behaviorType = "pod",
                             .canShoot = true,
                             .shootCooldown = 0.50f};

        _configs[ET::ENEMY_BASIC] = {.speed = -100.0f,
                                     .health = 50,
                                     .width = 22.0f * 0.05f * 800.0f / 22.0f,
                                     .height = 22.0f * 0.05f * 800.0f / 22.0f,
                                     .score = 100,
                                     .damage = 30,
                                     .behaviorType = "linear",
                                     .canShoot = false,
                                     .shootCooldown = 0.0f};

        _configs[ET::ENEMY_FAST] = {.speed = -200.0f,
                                    .health = 25,
                                    .width = 32.0f * 0.05f * 800.0f / 32.0f,
                                    .height = 30.0f * 0.05f * 800.0f / 32.0f,
                                    .score = 150,
                                    .damage = 20,
                                    .behaviorType = "zigzag",
                                    .canShoot = false,
                                    .shootCooldown = 0.0f};

        _configs[ET::ENEMY_TANK] = {.speed = -50.0f,
                                    .health = 150,
                                    .width = 30.0f * 0.1f * 800.0f / 30.0f,
                                    .height = 32.0f * 0.1f * 800.0f / 30.0f,
                                    .score = 300,
                                    .damage = 40,
                                    .behaviorType = "linear",
                                    .canShoot = false,
                                    .shootCooldown = 0.0f};

        _configs[ET::ENEMY_SHOOTER] = {.speed = -80.0f,
                                       .health = 75,
                                       .width = 22.0f * 0.05f * 800.0f / 22.0f,
                                       .height = 22.0f * 0.05f * 800.0f / 22.0f,
                                       .score = 200,
                                       .damage = 25,
                                       .behaviorType = "shooter",
                                       .canShoot = true,
                                       .shootCooldown = 2.0f};

        _configs[ET::ENEMY_BOSS] = {.speed = -50.0f,
                                    .health = 1000,
                                    .width = 155.0f * 0.2f * 800.0f / 155.0f,
                                    .height = 203.0f * 0.2f * 800.0f / 155.0f,
                                    .score = 5000,
                                    .damage = 50,
                                    .behaviorType = "boss",
                                    .canShoot = true,
                                    .shootCooldown = 1.0f};

        _configs[ET::ENEMY_BOSS_FINAL] = {.speed = -40.0f,
                                          .health = 2500,
                                          .width = 100.0f,
                                          .height = 50.0f,
                                          .score = 15000,
                                          .damage = 75,
                                          .behaviorType = "boss_final",
                                          .canShoot = true,
                                          .shootCooldown = 0.8f};

        _configs[ET::PLAYER_MISSILE] = {.speed = 500.0f,
                                        .health = 1,
                                        .width = 50.0f * 0.025f * 800.0f / 50.0f,
                                        .height = 5.0f * 0.025f * 800.0f / 50.0f,
                                        .score = 0,
                                        .damage = 25,
                                        .behaviorType = "none",
                                        .canShoot = false,
                                        .shootCooldown = 0.0f};

        _configs[ET::ENEMY_MISSILE] = {.speed = -300.0f,
                                       .health = 1,
                                       .width = 50.0f * 0.025f * 800.0f / 50.0f,
                                       .height = 5.0f * 0.025f * 800.0f / 50.0f,
                                       .score = 0,
                                       .damage = 20,
                                       .behaviorType = "none",
                                       .canShoot = false,
                                       .shootCooldown = 0.0f};

        _configs[ET::ENEMY_MISSILE_HEAVY] = {.speed = -250.0f,
                                             .health = 1,
                                             .width = 35.0f * 0.05f * 800.0f / 35.0f,
                                             .height = 19.0f * 0.05f * 800.0f / 35.0f,
                                             .score = 0,
                                             .damage = 40,
                                             .behaviorType = "none",
                                             .canShoot = false,
                                             .shootCooldown = 0.0f};

        _configs[ET::POWERUP_HEALTH] = {.speed = -80.0f,
                                        .health = 1,
                                        .width = 20.0f,
                                        .height = 20.0f,
                                        .score = 0,
                                        .damage = 0,
                                        .behaviorType = "none",
                                        .canShoot = false,
                                        .shootCooldown = 0.0f};

        _configs[ET::POWERUP_WEAPON] = {.speed = -80.0f,
                                        .health = 1,
                                        .width = 20.0f,
                                        .height = 20.0f,
                                        .score = 0,
                                        .damage = 0,
                                        .behaviorType = "none",
                                        .canShoot = false,
                                        .shootCooldown = 0.0f};

        _configs[ET::POWERUP_SHIELD] = {.speed = -80.0f,
                                        .health = 1,
                                        .width = 20.0f,
                                        .height = 20.0f,
                                        .score = 0,
                                        .damage = 0,
                                        .behaviorType = "none",
                                        .canShoot = false,
                                        .shootCooldown = 0.0f};

        _configs[ET::POWERUP_SPEED] = {.speed = -80.0f,
                                       .health = 1,
                                       .width = 20.0f,
                                       .height = 20.0f,
                                       .score = 0,
                                       .damage = 0,
                                       .behaviorType = "none",
                                       .canShoot = false,
                                       .shootCooldown = 0.0f};

        _configs[ET::PLAYER_LASER] = {.speed = 600.0f,
                                      .health = 1,
                                      .width = 60.0f * 0.025f * 800.0f / 50.0f,
                                      .height = 8.0f * 0.025f * 800.0f / 50.0f,
                                      .score = 0,
                                      .damage = 40,
                                      .behaviorType = "none",
                                      .canShoot = false,
                                      .shootCooldown = 0.0f};

        _configs[ET::ENEMY_LASER] = {.speed = -400.0f,
                                     .health = 1,
                                     .width = 50.0f * 0.025f * 800.0f / 50.0f,
                                     .height = 5.0f * 0.025f * 800.0f / 50.0f,
                                     .score = 0,
                                     .damage = 15,
                                     .behaviorType = "none",
                                     .canShoot = false,
                                     .shootCooldown = 0.0f};

        _configs[ET::PLAYER_BOMB] = {.speed = 200.0f,
                                     .health = 1,
                                     .width = 32.0f,
                                     .height = 32.0f,
                                     .score = 0,
                                     .damage = 100,
                                     .behaviorType = "none",
                                     .canShoot = false,
                                     .shootCooldown = 0.0f};

        _configs[ET::WALL] = {.speed = -100.0f,
                              .health = 9999,
                              .width = 200.0f,
                              .height = 80.0f,
                              .score = 0,
                              .damage = 9999,
                              .behaviorType = "none",
                              .canShoot = false,
                              .shootCooldown = 0.0f};

        _configs[ET::OBSTACLE] = {.speed = -100.0f,
                                  .health = 50,
                                  .width = 64.0f,
                                  .height = 64.0f,
                                  .score = 0,
                                  .damage = 9999,
                                  .behaviorType = "none",
                                  .canShoot = false,
                                  .shootCooldown = 0.0f};
    }

    std::unordered_map<network::payload::EntityType, EntityConfig> _configs;
    EntityConfig _defaultConfig;
};

} // namespace rtype

#endif // ENEMY_CONFIG_HPP
