#include "LevelLoader.hpp"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

namespace rtype {

using json = nlohmann::json;

LevelData LevelLoader::loadFromFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[LevelLoader] Failed to open file: " << path << std::endl;
        return LevelData{};
    }

    std::string jsonStr((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    return loadFromJson(jsonStr);
}

LevelData LevelLoader::loadFromJson(const std::string &jsonStr) {
    LevelData level;

    try {
        json j = json::parse(jsonStr);

        if (j.contains("header")) {
            const auto &header = j["header"];
            level.header.levelId = header.value("level_id", 1);
            level.header.name = header.value("name", "Unnamed Level");
            level.header.gameMode = header.value("game_mode", 1);
            level.header.seed = header.value("seed", 0);
        }

        if (j.contains("obstacles")) {
            const auto &obstacles = j["obstacles"];

            if (obstacles.contains("walls")) {
                for (const auto &wall : obstacles["walls"]) {
                    WallData wd;
                    wd.position = parseWallPosition(wall.value("position", "TOP"));
                    wd.worldX = wall.value("world_x", 0.0f);
                    wd.length = wall.value("length", 100.0f);
                    wd.height = wall.value("height", 50.0f);
                    level.obstacles.walls.push_back(wd);
                }
            }

            if (obstacles.contains("blocks")) {
                for (const auto &block : obstacles["blocks"]) {
                    BlockData bd;
                    bd.worldX = block.value("world_x", 0.0f);
                    bd.y = block.value("y", 0.0f);
                    bd.width = block.value("width", 32.0f);
                    bd.height = block.value("height", 32.0f);
                    bd.health = block.value("health", 50);
                    bd.destructible = block.value("destructible", true);
                    level.obstacles.blocks.push_back(bd);
                }
            }
        }

        if (j.contains("powerups")) {
            for (const auto &powerup : j["powerups"]) {
                PowerupSpawnData pd;
                pd.type = parsePowerupType(powerup.value("type", "HEALTH"));
                pd.worldX = powerup.value("world_x", 0.0f);
                pd.y = powerup.value("y", 0.0f);
                level.powerups.push_back(pd);
            }
        }

        if (j.contains("waves")) {
            for (const auto &wave : j["waves"]) {
                WaveData wd;
                wd.id = wave.value("id", 0);
                wd.delayBefore = wave.value("delay_before", 3.0f);
                wd.duration = wave.value("duration", 10.0f);
                wd.endCondition = parseEndCondition(wave.value("end_condition", "ALL_DEAD"));
                wd.isBoss = wave.value("is_boss", false);

                if (wave.contains("spawns")) {
                    for (const auto &spawn : wave["spawns"]) {
                        EnemySpawnData es;
                        es.type = parseEnemyType(spawn.value("type", "BASIC"));
                        es.delay = spawn.value("delay", 0.0f);
                        es.y = spawn.value("y", -1.0f);
                        wd.spawns.push_back(es);
                    }
                }

                level.waves.push_back(wd);
            }
        }

        std::cout << "[LevelLoader] Loaded level " << (int)level.header.levelId << ": "
                  << level.header.name << " (" << level.waves.size() << " waves, "
                  << level.obstacles.walls.size() << " walls, " << level.obstacles.blocks.size()
                  << " blocks)" << std::endl;

    } catch (const json::exception &e) {
        std::cerr << "[LevelLoader] JSON parse error: " << e.what() << std::endl;
        return LevelData{};
    }

    return level;
}

LevelData LevelLoader::getDefaultLevel(uint8_t levelId) {
    LevelData level;
    level.header.levelId = levelId;
    level.header.gameMode = 1;

    switch (levelId) {
        case 1:
            level.header.name = "Stage 1 - The Beginning";
            {
                WaveData w1;
                w1.id = 1;
                w1.duration = 8.0f;
                w1.spawns = {{network::payload::EntityType::ENEMY_BASIC, 0.0f, 100.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 1.0f, 200.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 2.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 3.0f, 400.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 4.0f, 500.0f}};
                level.waves.push_back(w1);

                WaveData w2;
                w2.id = 2;
                w2.duration = 10.0f;
                w2.spawns = {{network::payload::EntityType::ENEMY_BASIC, 0.0f, 150.0f},
                             {network::payload::EntityType::ENEMY_FAST, 1.0f, 250.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 2.0f, 350.0f},
                             {network::payload::EntityType::ENEMY_FAST, 3.0f, 450.0f}};
                level.waves.push_back(w2);

                WaveData w3;
                w3.id = 3;
                w3.duration = 12.0f;
                w3.spawns = {{network::payload::EntityType::ENEMY_TANK, 0.0f, 200.0f},
                             {network::payload::EntityType::ENEMY_BASIC, 2.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_TANK, 4.0f, 400.0f}};
                level.waves.push_back(w3);

                WaveData boss;
                boss.id = 4;
                boss.duration = 60.0f;
                boss.isBoss = true;
                boss.spawns = {{network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f}};
                level.waves.push_back(boss);
            }
            break;

        case 2:
            level.header.name = "Stage 2 - The Storm";
            {
                WaveData w1;
                w1.id = 1;
                w1.duration = 10.0f;
                w1.spawns = {{network::payload::EntityType::ENEMY_FAST, 0.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 0.5f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 1.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 1.5f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 2.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 2.5f, -1.0f}};
                level.waves.push_back(w1);

                WaveData w2;
                w2.id = 2;
                w2.duration = 12.0f;
                w2.spawns = {{network::payload::EntityType::ENEMY_TANK, 0.0f, 150.0f},
                             {network::payload::EntityType::ENEMY_TANK, 2.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_TANK, 4.0f, 450.0f}};
                level.waves.push_back(w2);

                WaveData w3;
                w3.id = 3;
                w3.duration = 15.0f;
                w3.spawns = {{network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 100.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 2.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 4.0f, 500.0f},
                             {network::payload::EntityType::ENEMY_FAST, 6.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 7.0f, -1.0f}};
                level.waves.push_back(w3);

                WaveData boss;
                boss.id = 4;
                boss.duration = 60.0f;
                boss.isBoss = true;
                boss.spawns = {{network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 10.0f, 100.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 10.0f, 400.0f}};
                level.waves.push_back(boss);
            }
            break;

        case 3:
            level.header.name = "Stage 3 - Final Stand";
            {
                WaveData w1;
                w1.id = 1;
                w1.duration = 12.0f;
                w1.spawns = {{network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 100.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 1.0f, 200.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 2.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 3.0f, 400.0f},
                             {network::payload::EntityType::ENEMY_TANK, 5.0f, 250.0f}};
                level.waves.push_back(w1);

                WaveData w2;
                w2.id = 2;
                w2.duration = 15.0f;
                w2.spawns = {{network::payload::EntityType::ENEMY_TANK, 0.0f, 150.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 450.0f},
                             {network::payload::EntityType::ENEMY_FAST, 3.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 3.5f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 4.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 6.0f, 300.0f}};
                level.waves.push_back(w2);

                WaveData w3;
                w3.id = 3;
                w3.duration = 20.0f;
                w3.endCondition = WaveEndCondition::TIME;
                w3.spawns = {{network::payload::EntityType::ENEMY_FAST, 0.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 1.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 2.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 5.0f, 150.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 5.0f, 450.0f},
                             {network::payload::EntityType::ENEMY_TANK, 10.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_FAST, 12.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 13.0f, -1.0f}};
                level.waves.push_back(w3);

                WaveData boss;
                boss.id = 4;
                boss.duration = 90.0f;
                boss.isBoss = true;
                boss.spawns = {{network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 15.0f, 100.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 15.0f, 400.0f},
                               {network::payload::EntityType::ENEMY_TANK, 30.0f, 150.0f},
                               {network::payload::EntityType::ENEMY_TANK, 30.0f, 350.0f}};
                level.waves.push_back(boss);
            }
            break;

        case 4:
            level.header.name = "Stage 4 - Deep Space";
            {
                WaveData w1;
                w1.id = 1;
                w1.duration = 12.0f;
                w1.spawns = {{network::payload::EntityType::ENEMY_FAST, 0.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 0.5f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 1.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 2.0f, 150.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 2.0f, 450.0f},
                             {network::payload::EntityType::ENEMY_TANK, 4.0f, 300.0f}};
                level.waves.push_back(w1);

                WaveData w2;
                w2.id = 2;
                w2.duration = 15.0f;
                w2.spawns = {{network::payload::EntityType::ENEMY_TANK, 0.0f, 100.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 300.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 500.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 3.0f, 200.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 3.0f, 400.0f}};
                level.waves.push_back(w2);

                WaveData boss;
                boss.id = 3;
                boss.duration = 90.0f;
                boss.isBoss = true;
                boss.spawns = {{network::payload::EntityType::ENEMY_BOSS, 0.0f, 250.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 12.0f, 100.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 12.0f, 500.0f}};
                level.waves.push_back(boss);
            }
            break;

        case 5:
        default:
            level.header.name = "Stage 5 - Mothership Assault";
            {
                WaveData w1;
                w1.id = 1;
                w1.duration = 14.0f;
                w1.spawns = {{network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 100.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 250.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 400.0f},
                             {network::payload::EntityType::ENEMY_SHOOTER, 0.0f, 550.0f},
                             {network::payload::EntityType::ENEMY_TANK, 3.0f, 175.0f},
                             {network::payload::EntityType::ENEMY_TANK, 3.0f, 475.0f}};
                level.waves.push_back(w1);

                WaveData w2;
                w2.id = 2;
                w2.duration = 16.0f;
                w2.spawns = {{network::payload::EntityType::ENEMY_TANK, 0.0f, 80.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 200.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 400.0f},
                             {network::payload::EntityType::ENEMY_TANK, 0.0f, 520.0f},
                             {network::payload::EntityType::ENEMY_FAST, 4.0f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 4.5f, -1.0f},
                             {network::payload::EntityType::ENEMY_FAST, 5.0f, -1.0f}};
                level.waves.push_back(w2);

                WaveData boss;
                boss.id = 3;
                boss.duration = 120.0f;
                boss.isBoss = true;
                boss.spawns = {{network::payload::EntityType::ENEMY_BOSS_FINAL, 0.0f, 220.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 15.0f, 80.0f},
                               {network::payload::EntityType::ENEMY_SHOOTER, 15.0f, 520.0f},
                               {network::payload::EntityType::ENEMY_TANK, 35.0f, 120.0f},
                               {network::payload::EntityType::ENEMY_TANK, 35.0f, 480.0f}};
                level.waves.push_back(boss);
            }
            break;
    }

    return level;
}

network::payload::EntityType LevelLoader::parseEnemyType(const std::string &type) {
    if (type == "BASIC")
        return network::payload::EntityType::ENEMY_BASIC;
    if (type == "FAST")
        return network::payload::EntityType::ENEMY_FAST;
    if (type == "TANK")
        return network::payload::EntityType::ENEMY_TANK;
    if (type == "SHOOTER")
        return network::payload::EntityType::ENEMY_SHOOTER;
    if (type == "BOSS")
        return network::payload::EntityType::ENEMY_BOSS;
    if (type == "BOSS_FINAL")
        return network::payload::EntityType::ENEMY_BOSS_FINAL;
    return network::payload::EntityType::ENEMY_BASIC;
}

network::payload::EntityType LevelLoader::parsePowerupType(const std::string &type) {
    if (type == "HEALTH")
        return network::payload::EntityType::POWERUP_HEALTH;
    if (type == "WEAPON")
        return network::payload::EntityType::POWERUP_WEAPON;
    if (type == "SHIELD")
        return network::payload::EntityType::POWERUP_SHIELD;
    if (type == "SPEED")
        return network::payload::EntityType::POWERUP_SPEED;
    return network::payload::EntityType::POWERUP_HEALTH;
}

WallPosition LevelLoader::parseWallPosition(const std::string &pos) {
    if (pos == "BOTTOM")
        return WallPosition::BOTTOM;
    return WallPosition::TOP;
}

WaveEndCondition LevelLoader::parseEndCondition(const std::string &cond) {
    if (cond == "TIME")
        return WaveEndCondition::TIME;
    return WaveEndCondition::ALL_DEAD;
}

} // namespace rtype
