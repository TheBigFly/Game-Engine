#ifndef PACKET_BUILDER_HPP
#define PACKET_BUILDER_HPP

#include <string>
#include <vector>

#include "Packet.hpp"
#include "PacketType.hpp"
#include "PayloadTypes.hpp"

namespace network {

class PacketBuilder {
  public:
    static Packet connect(const std::string &playerName) {
        Packet packet(PacketType::CONNECT);
        packet << payload::Connect(playerName.c_str());
        return packet;
    }

    static Packet connectAck(uint32_t clientId, uint32_t tickRate = 60) {
        Packet packet(PacketType::CONNECT_ACK);
        packet << payload::ConnectAck{clientId, tickRate};
        return packet;
    }

    static Packet disconnect(uint32_t clientId, uint8_t reason = 0) {
        Packet packet(PacketType::DISCONNECT);
        packet << payload::Disconnect{clientId, reason};
        return packet;
    }

    static Packet playerInput(uint8_t playerId, int8_t moveX, int8_t moveY, bool shoot,
                              bool attachPod, uint32_t sequence) {
        Packet packet(PacketType::PLAYER_INPUT);
        packet << payload::PlayerInput{playerId, moveX, moveY, shoot, attachPod, sequence};
        return packet;
    }

    static Packet playerPosition(uint8_t playerId, float x, float y, float vx = 0.0f,
                                 float vy = 0.0f) {
        Packet packet(PacketType::PLAYER_POSITION);
        packet << payload::PlayerPosition{playerId, x, y, vx, vy};
        return packet;
    }

    static Packet playerShoot(uint8_t playerId, float originX, float originY, float dirX = 1.0f,
                              float dirY = 0.0f, uint8_t weaponType = 0) {
        Packet packet(PacketType::PLAYER_SHOOT);
        packet << payload::PlayerShoot{playerId, originX, originY, dirX, dirY, weaponType};
        return packet;
    }

    static Packet playerDeath(uint8_t playerId, uint32_t killedBy = 0) {
        Packet packet(PacketType::PLAYER_DEATH);
        packet << payload::PlayerDeath{playerId, killedBy};
        return packet;
    }

    static Packet playerRespawn(uint8_t playerId, float x, float y, int32_t health = 100) {
        Packet packet(PacketType::PLAYER_RESPAWN);
        packet << payload::PlayerRespawn{playerId, x, y, health};
        return packet;
    }

    static Packet entitySpawn(uint32_t entityId, payload::EntityType type, float x, float y,
                              float vx = 0.0f, float vy = 0.0f, int32_t health = 100,
                              float width = 0.0f, float height = 0.0f, uint8_t playerIndex = 0) {
        Packet packet(PacketType::ENTITY_SPAWN);
        packet << payload::EntitySpawn{entityId, type,   x,     y,      vx,
                                       vy,       health, width, height, playerIndex};
        return packet;
    }

    static Packet entityDestroy(uint32_t entityId) {
        Packet packet(PacketType::ENTITY_DESTROY);
        packet << payload::EntityDestroy{entityId};
        return packet;
    }

    static Packet entityPosition(uint32_t entityId, float x, float y, float vx = 0.0f,
                                 float vy = 0.0f) {
        Packet packet(PacketType::ENTITY_POSITION);
        packet << payload::EntityPosition{entityId, x, y, vx, vy};
        return packet;
    }

    static Packet entityHealth(uint32_t entityId, int8_t current, int8_t max = 100) {
        Packet packet(PacketType::ENTITY_HEALTH);
        packet << payload::EntityHealth{static_cast<int32_t>(entityId), current, max};
        return packet;
    }

    static Packet worldUpdate(const std::vector<payload::WorldUpdateEntry> &entries) {
        Packet packet(PacketType::WORLD_UPDATE);
        payload::WorldUpdateHeader header;
        header.entityCount = static_cast<uint8_t>(entries.size());
        packet << header;
        for (const auto &entry : entries) {
            packet << entry;
        }
        return packet;
    }

    static Packet scoreUpdate(uint8_t playerId, uint32_t score) {
        Packet packet(PacketType::SCORE_UPDATE);
        packet << payload::ScoreUpdate{playerId, score};
        return packet;
    }

    static Packet levelChange(uint8_t newLevelId) {
        Packet packet(PacketType::LEVEL_CHANGE);
        packet << payload::LevelChange{newLevelId};
        return packet;
    }

    static Packet levelTransition(uint8_t completedLevel, uint8_t nextLevel, uint32_t score1,
                                  uint32_t score2, uint32_t score3, uint32_t score4) {
        Packet packet(PacketType::LEVEL_TRANSITION);
        packet << payload::LevelTransition{completedLevel, nextLevel, score1,
                                           score2,         score3,    score4};
        return packet;
    }

    static Packet gameStart(uint8_t levelId, uint8_t maxPlayers, uint8_t currentPlayers,
                            uint32_t seed) {
        Packet packet(PacketType::GAME_START);
        packet << payload::GameStart{levelId, maxPlayers, currentPlayers, seed};
        return packet;
    }

    static Packet gameEnd(bool victory, uint32_t finalScore, uint32_t timePlayed,
                          uint8_t playerCount, uint32_t score1, uint32_t score2, uint32_t score3,
                          uint32_t score4, bool isEndlessMode = false, uint32_t waveReached = 0,
                          float survivalTime = 0.0f) {
        Packet packet(PacketType::GAME_END);
        packet << payload::GameEnd{victory,     finalScore,   timePlayed,   playerCount,
                                   score1,      score2,       score3,       score4,
                                   isEndlessMode, waveReached, survivalTime};
        return packet;
    }

    static Packet ping(uint32_t timestamp) {
        Packet packet(PacketType::PING);
        packet << payload::Ping{timestamp};
        return packet;
    }

    static Packet pong(uint32_t originalTimestamp, uint32_t serverTimestamp) {
        Packet packet(PacketType::PONG);
        packet << payload::Pong{originalTimestamp, serverTimestamp};
        return packet;
    }

    static Packet playerReady(bool ready) {
        Packet packet(PacketType::PLAYER_READY);
        packet << payload::PlayerReady{ready};
        return packet;
    }

    static Packet readyStatus(uint8_t playerCount, uint8_t readyCount, bool p1, bool p2, bool p3,
                              bool p4) {
        Packet packet(PacketType::READY_STATUS);
        packet << payload::ReadyStatus{playerCount, readyCount, p1, p2, p3, p4};
        return packet;
    }

    static Packet respawnCountdown(float timeRemaining, float totalTime) {
        Packet packet(PacketType::RESPAWN_COUNTDOWN);
        packet << payload::RespawnCountdown{timeRemaining, totalTime};
        return packet;
    }

    static Packet endlessInfo(uint32_t waveNumber, float survivalTime, float difficultyMultiplier,
                              bool bossActive) {
        Packet packet(PacketType::ENDLESS_INFO);
        packet << payload::EndlessInfo{waveNumber, survivalTime, difficultyMultiplier, bossActive};
        return packet;
    }
};

} // namespace network

#endif
