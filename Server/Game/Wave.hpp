#ifndef WAVE_HPP
#define WAVE_HPP

#include <vector>
#include <cstdint>
#include <string>
#include "../../Network/Protocol/PayloadTypes.hpp"

namespace rtype {

    struct EnemySpawn {
        network::payload::EntityType type;
        float delayFromWaveStart;
        float yPosition;

        EnemySpawn(network::payload::EntityType t, float delay, float y = -1.0f)
            : type(t), delayFromWaveStart(delay), yPosition(y) {}
    };

    struct Wave {
        std::vector<EnemySpawn> enemies;
        float duration;
        bool isBossWave = false;

        Wave() : duration(10.0f) {}

        Wave& addEnemy(network::payload::EntityType type, float delay, float y = -1.0f) {
            enemies.emplace_back(type, delay, y);
            return *this;
        }

        Wave& setDuration(float d) { duration = d; return *this; }
        Wave& setBossWave(bool boss = true) { isBossWave = boss; return *this; }
    };

    struct Level {
        uint8_t levelId;
        std::vector<Wave> waves;
        std::string name;

        Level(uint8_t id, const std::string& n) : levelId(id), name(n) {}
        Level& addWave(const Wave& wave) { waves.push_back(wave); return *this; }
    };

    class LevelFactory {
    public:
        static Level createLevel1() {
            Level level(1, "Stage 1 - The Beginning");

            Wave wave1;
            wave1.setDuration(8.0f);
            for (int i = 0; i < 5; ++i) {
                wave1.addEnemy(network::payload::EntityType::ENEMY_BASIC,
                               i * 1.0f, 100.0f + i * 80.0f);
            }
            level.addWave(wave1);

            Wave wave2;
            wave2.setDuration(10.0f);
            for (int i = 0; i < 3; ++i) {
                wave2.addEnemy(network::payload::EntityType::ENEMY_BASIC, i * 0.8f, 150.0f);
                wave2.addEnemy(network::payload::EntityType::ENEMY_FAST, i * 0.8f + 0.4f, 450.0f);
            }
            level.addWave(wave2);

            Wave wave3;
            wave3.setDuration(8.0f);
            wave3.addEnemy(network::payload::EntityType::ENEMY_BASIC, 0.0f, 300.0f);
            wave3.addEnemy(network::payload::EntityType::ENEMY_BASIC, 0.5f, 200.0f);
            wave3.addEnemy(network::payload::EntityType::ENEMY_BASIC, 0.5f, 400.0f);
            wave3.addEnemy(network::payload::EntityType::ENEMY_BASIC, 1.0f, 100.0f);
            wave3.addEnemy(network::payload::EntityType::ENEMY_BASIC, 1.0f, 500.0f);
            level.addWave(wave3);

            Wave wave4;
            wave4.setDuration(12.0f);
            wave4.addEnemy(network::payload::EntityType::ENEMY_TANK, 0.0f, 200.0f);
            wave4.addEnemy(network::payload::EntityType::ENEMY_TANK, 2.0f, 400.0f);
            wave4.addEnemy(network::payload::EntityType::ENEMY_BASIC, 1.0f, 100.0f);
            wave4.addEnemy(network::payload::EntityType::ENEMY_BASIC, 1.0f, 500.0f);
            wave4.addEnemy(network::payload::EntityType::ENEMY_FAST, 3.0f, 300.0f);
            level.addWave(wave4);

            Wave wave5;
            wave5.setDuration(15.0f);
            wave5.addEnemy(network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 150.0f);
            wave5.addEnemy(network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 450.0f);
            for (int i = 0; i < 4; ++i) {
                wave5.addEnemy(network::payload::EntityType::ENEMY_BASIC, 2.0f + i * 1.5f);
            }
            level.addWave(wave5);

            Wave bossWave;
            bossWave.setDuration(60.0f).setBossWave(true);
            bossWave.addEnemy(network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f);
            level.addWave(bossWave);

            return level;
        }

        static Level createLevel2() {
            Level level(2, "Stage 2 - The Assault");

            Wave wave1;
            wave1.setDuration(10.0f);
            for (int i = 0; i < 8; ++i) {
                wave1.addEnemy(network::payload::EntityType::ENEMY_FAST, i * 0.5f);
            }
            level.addWave(wave1);

            Wave wave2;
            wave2.setDuration(12.0f);
            for (int i = 0; i < 4; ++i) {
                wave2.addEnemy(network::payload::EntityType::ENEMY_TANK, i * 2.0f, 150.0f + i * 100.0f);
            }
            level.addWave(wave2);

            Wave wave3;
            wave3.setDuration(15.0f);
            for (int i = 0; i < 6; ++i) {
                wave3.addEnemy(network::payload::EntityType::ENEMY_SHOOTER, i * 1.0f);
            }
            level.addWave(wave3);

            Wave bossWave;
            bossWave.setDuration(90.0f).setBossWave(true);
            bossWave.addEnemy(network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f);
            bossWave.addEnemy(network::payload::EntityType::ENEMY_SHOOTER, 10.0f, 100.0f);
            bossWave.addEnemy(network::payload::EntityType::ENEMY_SHOOTER, 10.0f, 500.0f);
            level.addWave(bossWave);

            return level;
        }

        static Level getLevel(uint8_t levelId) {
            switch (levelId) {
                case 1: return createLevel1();
                case 2: return createLevel2();
                default: return createLevel1();
            }
        }
    };

}

#endif