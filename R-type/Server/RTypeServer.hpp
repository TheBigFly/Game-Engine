#ifndef RTYPE_SERVER_HPP
#define RTYPE_SERVER_HPP

#include "Network/Asio/AsioServer.hpp"
#include "Network/Interface/IServer.hpp"
#include "Network/Protocol/Packet.hpp"
#include "Network/Protocol/PacketBuilder.hpp"
#include "Network/Protocol/PayloadTypes.hpp"

#include "Ecs/Components/Comp_Collision.hpp"
#include "Ecs/Components/Comp_Damage.hpp"
#include "Ecs/Components/Comp_Destructible.hpp"
#include "Ecs/Components/Comp_EntityType.hpp"
#include "Ecs/Components/Comp_FireCooldown.hpp"
#include "Ecs/Components/Comp_Health.hpp"
#include "Ecs/Components/Comp_Input.hpp"
#include "Ecs/Components/Comp_Lifetime.hpp"
#include "Ecs/Components/Comp_NetworkId.hpp"
#include "Ecs/Components/Comp_Owner.hpp"
#include "Ecs/Components/Comp_PodState.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "Ecs/Components/Comp_Velocity.hpp"
#include "Ecs/Registry/Registry.hpp"

#include "Ecs/Systems/Sys_Movement.hpp"
#include "Game/EnemyConfig.hpp"
#include "Game/GameConfig.hpp"
#include "Game/WaveManager.hpp"
#include "Systems/ServerContext.hpp"
#include "Systems/Sys_Bounds.hpp"
#include "Systems/Sys_CleanupProcessing.hpp"
#include "Systems/Sys_DamageProcessing.hpp"
#include "Systems/Sys_EnemyAI.hpp"
#include "Systems/Sys_GameRules.hpp"
#include "Systems/Sys_InputProcessing.hpp"
#include "Systems/Sys_NetworkSync.hpp"
#include "Systems/Sys_ServerCollision.hpp"
#include "Systems/Sys_ServerLifetime.hpp"
#include "Systems/Sys_Shooting.hpp"
#include "Systems/Sys_WaveSpawner.hpp"

#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace rtype {

using GameState = system::GameState;

struct PlayerData {
    network::ClientId clientId;
    uint32_t networkId;
    std::string name;
    uint32_t score = 0;
    bool connected = true;
    bool readyForNextLevel = false;
    std::chrono::steady_clock::time_point lastActivity;
    uint32_t lastInputSequence = 0;
    uint8_t playerIndex = 0;
};

class RTypeServer : public network::AsioServer {
  public:
    RTypeServer();
    ~RTypeServer() override = default;

    void setExpectedPlayers(const std::vector<std::string> &playerNames);
    void setLevel(uint8_t levelId);
    void setGameMode(uint8_t mode);
    void setSeed(uint32_t seed);
    bool isEndlessMode() const { return _gameMode == 1; }

    bool start(uint16_t port) override;
    void stop() override;
    bool isRunning() const override;

    void update(float deltaTime);

    GameState getState() const { return _context.gameState; }
    uint32_t getTotalScore() const;
    uint8_t getAlivePlayerCount() const;

  protected:
    void onClientConnect(network::ClientId clientId) override;
    void onClientDisconnect(network::ClientId clientId) override;
    void onClientReceive(network::ClientId clientId, const network::Packet &packet) override;
    void onServerError(const std::string &error) override;

  private:
    void handlePlayerInput(network::ClientId clientId, network::Packet &packet);
    void handlePing(network::ClientId clientId, network::Packet &packet);

    void runSystems();
    void processSystemResults();
    void processSpawnRequests();
    void processMissileRequests();
    void processHealthUpdates();
    void processScoreUpdates();
    void processDestroyRequests();
    void processPlayerDeaths();
    void processPowerupSpawns();
    void processGameStateChanges();
    void checkGameState();

    uint32_t spawnEntity(float x, float y, network::payload::EntityType type, float vx = 0,
                         float vy = 0, int32_t health = 100, uint32_t ownerId = 0);
    void destroyEntity(uint32_t networkId);
    void spawnPlayer(network::ClientId clientId, const std::string &name);
    void killPlayer(uint32_t playerNetId);
    void addScore(uint32_t playerNetId, uint32_t points);
    void spawnObstacle(const ObstacleSpawn &obs);
    void loadNextLevel();
    PlayerData *getPlayerByNetworkId(uint32_t networkId);
    PlayerData *getPlayerByClientId(network::ClientId clientId);

    void broadcastEntitySpawn(uint32_t netId, network::payload::EntityType type, float x, float y,
                              float vx, float vy, int32_t health, float width = 0.0f,
                              float height = 0.0f, uint8_t playerIndex = 0);
    void broadcastEntityDestroy(uint32_t netId);
    void broadcastEntityPosition(uint32_t netId, float x, float y, float vx, float vy);
    void broadcastEntityHealth(uint32_t netId, int32_t current, int32_t max);
    void broadcastScoreUpdate(uint32_t playerNetId, uint32_t score);
    void broadcastGameStart();
    void broadcastGameEnd(bool victory);
    void broadcastLevelTransition(uint8_t completedLevel, uint8_t nextLevel);
    void broadcastReadyStatus();
    void broadcastRespawnCountdown(network::ClientId clientId, float timeRemaining,
                                   float totalTime);
    uint8_t collectPlayerScores(uint32_t outScores[4]) const;
    void broadcastWorldUpdate(const std::vector<network::payload::WorldUpdateEntry> &entries);
    void sendGameStateToClient(network::ClientId clientId);
    void respawnDeadPlayers();
    void updateDeadPlayerRespawns(float deltaTime);
    void respawnPlayer(network::ClientId clientId, const std::string &name);
    void handlePlayerReady(network::ClientId clientId, bool ready);
    void handlePlayerLeave(network::ClientId clientId);
    bool areAllPlayersReady() const;
    void resetPlayersReady();

    size_t findEntityByNetworkId(uint32_t networkId) const;
    void registerComponents();
    void initializeSystems();
    void setupContextCallbacks();
    void updateContextState();

    Registry _registry;
    system::ServerContext _context;

    std::shared_ptr<system::InputProcessing> _inputProcessing;
    std::shared_ptr<system::Shooting> _shooting;
    std::shared_ptr<ecs::system::Movement> _movement;
    std::shared_ptr<system::EnemyAI> _enemyAI;
    std::shared_ptr<system::ServerCollision> _collision;
    std::shared_ptr<system::DamageProcessing> _damageProcessing;
    std::shared_ptr<system::Bounds> _bounds;
    std::shared_ptr<system::ServerLifetime> _lifetime;
    std::shared_ptr<system::CleanupProcessing> _cleanupProcessing;
    std::shared_ptr<system::WaveSpawner> _waveSpawner;
    std::shared_ptr<system::GameRules> _gameRules;
    std::shared_ptr<system::NetworkSync> _networkSync;

    WaveManager _waveManager;
    uint8_t _levelId = 1;
    uint8_t _gameMode = 0; // 0 = NORMAL, 1 = ENDLESS
    uint32_t _seed = 0;

    // Endless mode respawn
    struct DeadPlayer {
        network::ClientId clientId;
        std::string name;
        float respawnTimer;
        float initialRespawnTime;
    };
    std::vector<DeadPlayer> _deadPlayers;
    static constexpr float BASE_RESPAWN_DELAY = 5.0f;
    static constexpr float RESPAWN_DELAY_INCREMENT = 0.5f;
    static constexpr float MAX_RESPAWN_DELAY = 30.0f;

    float calculateRespawnDelay() const;
    std::unordered_map<uint32_t, size_t> _networkToEntity;
    uint32_t _nextNetworkId = 1;

    std::unordered_map<network::ClientId, PlayerData> _players;
    std::vector<std::string> _expectedPlayers;
    uint8_t _connectedPlayers = 0;

    std::unordered_map<uint32_t, network::payload::EntityType> _entityTypes;
    float _gameTime = 0.0f;
    float _endGameTimer = 0.0f;
    bool _bossSpawned = false;

    uint32_t _serverSequence = 0;

    static constexpr float END_GAME_DELAY = 1.5f;
    static constexpr uint8_t MAX_LEVEL = 5;
    static constexpr float LEVEL_TRANSITION_DELAY = 2.0f;
    float _levelTransitionTimer = 0.0f;
    bool _isTransitioning = false;
};

} // namespace rtype

#endif
