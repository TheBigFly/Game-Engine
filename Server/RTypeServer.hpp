#ifndef RTYPE_SERVER_HPP
#define RTYPE_SERVER_HPP

#include "../Network/Interface/IServer.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "../Network/Protocol/Packet.hpp"
#include "../Network/Protocol/PacketBuilder.hpp"
#include "../Network/Protocol/PayloadTypes.hpp"

#include "../Ecs/Registry/Registry.hpp"
#include "../Ecs/Components/Comp_Position.hpp"
#include "../Ecs/Components/Comp_Velocity.hpp"
#include "../Ecs/Components/Comp_Health.hpp"
#include "../Ecs/Components/Comp_NetworkId.hpp"
#include "../Ecs/Components/Comp_Destructible.hpp"
#include "../Ecs/Components/Comp_Collision.hpp"
#include "../Ecs/Components/Comp_Lifetime.hpp"
#include "../Ecs/Components/Comp_EntityType.hpp"
#include "../Ecs/Components/Comp_Owner.hpp"
#include "../Ecs/Components/Comp_Damage.hpp"

#include "Game/GameConfig.hpp"
#include "Game/WaveManager.hpp"
#include "Systems/Sys_EnemyAI.hpp"
#include "Systems/Sys_ServerCollision.hpp"
#include "Systems/Sys_Bounds.hpp"
#include "Systems/Sys_ServerLifetime.hpp"
#include "../Ecs/Systems/Sys_Movement.hpp"

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <string>
#include <vector>
#include <chrono>
#include <iostream>

namespace rtype {

    enum class GameState {
        WAITING_PLAYERS,
        RUNNING,
        VICTORY,
        DEFEAT,
        ENDED
    };

    struct PlayerData {
        network::ClientId clientId;
        uint32_t networkId;
        std::string name;
        uint32_t score = 0;
        float fireCooldown = 0.0f;
        bool connected = true;
        std::chrono::steady_clock::time_point lastActivity;
    };

    class RTypeServer {
    public:
        RTypeServer(network::INetworkFactory& factory);
        ~RTypeServer() = default;

        void setExpectedPlayers(const std::vector<std::string>& playerNames);
        void setLevel(uint8_t levelId);
        void setSeed(uint32_t seed);

        bool start(uint16_t port);
        void stop();
        bool isRunning() const;

        void update(float deltaTime);

        GameState getState() const { return _state; }
        uint32_t getTotalScore() const;
        uint8_t getAlivePlayerCount() const;

    private:
        void onClientConnect(network::ClientId clientId);
        void onClientDisconnect(network::ClientId clientId);
        void onPacketReceived(network::ClientId clientId, const network::Packet& packet);

        void handlePlayerInput(network::ClientId clientId, network::Packet& packet);
        void handlePing(network::ClientId clientId, network::Packet& packet);

        void updateGame(float deltaTime);
        void updateSystems(float deltaTime);
        void processCollisions();
        void checkGameState();

        uint32_t spawnEntity(float x, float y, network::payload::EntityType type,
                            float vx = 0, float vy = 0, int32_t health = 100,
                            uint32_t ownerId = 0);
        void destroyEntity(uint32_t networkId);
        void spawnPlayerMissile(uint32_t playerNetId);
        void spawnEnemyMissile(uint32_t enemyNetId, float x, float y);
        void spawnPowerup(float x, float y);

        void spawnPlayer(network::ClientId clientId, const std::string& name);
        void killPlayer(uint32_t playerNetId);
        void respawnPlayer(uint32_t playerNetId);
        void addScore(uint32_t playerNetId, uint32_t points);
        PlayerData* getPlayerByNetworkId(uint32_t networkId);
        PlayerData* getPlayerByClientId(network::ClientId clientId);

        void broadcastEntitySpawn(uint32_t netId, network::payload::EntityType type,
                                  float x, float y, float vx, float vy, int32_t health);
        void broadcastEntityDestroy(uint32_t netId);
        void broadcastEntityPosition(uint32_t netId, float x, float y, float vx, float vy);
        void broadcastEntityHealth(uint32_t netId, int32_t current, int32_t max);
        void broadcastScoreUpdate(uint32_t playerNetId, uint32_t score);
        void broadcastGameStart();
        void broadcastGameEnd(bool victory);
        void syncAllPositions();
        void sendGameStateToClient(network::ClientId clientId);

        size_t findEntityByNetworkId(uint32_t networkId) const;
        void registerComponents();
        uint32_t getScoreForEnemy(network::payload::EntityType type);

        network::IServerPtr _network;

        Registry _registry;

        std::shared_ptr<system::EnemyAI> _enemyAI;
        std::shared_ptr<system::ServerCollision> _collision;
        std::shared_ptr<system::Bounds> _bounds;
        std::shared_ptr<system::ServerLifetime> _lifetime;
        std::shared_ptr<ecs::system::Movement> _movement;

        GameState _state = GameState::WAITING_PLAYERS;
        WaveManager _waveManager;
        uint8_t _levelId = 1;
        uint32_t _seed = 0;

        std::unordered_map<uint32_t, size_t> _networkToEntity;
        uint32_t _nextNetworkId = 1;

        std::unordered_map<network::ClientId, PlayerData> _players;
        std::vector<std::string> _expectedPlayers;
        uint8_t _connectedPlayers = 0;

        std::unordered_map<uint32_t, network::payload::EntityType> _entityTypes;

        float _syncTimer = 0.0f;
        float _gameTime = 0.0f;

        static constexpr float SYNC_INTERVAL = 0.05f;
        static constexpr float RESPAWN_DELAY = 3.0f;
        static constexpr uint8_t MAX_LIVES = 3;
    };

}

#endif