/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** BombermanGame - Main game server using ECS
*/

#ifndef BOMBERMAN_GAME_HPP
#define BOMBERMAN_GAME_HPP

// Lib/Ecs components
#include "../../Lib/Ecs/Components/Comp_BombermanBomb.hpp"
#include "../../Lib/Ecs/Components/Comp_BombermanEntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_BombermanExplosion.hpp"
#include "../../Lib/Ecs/Components/Comp_BombermanPlayer.hpp"
#include "../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../Lib/Ecs/Components/Comp_GridPosition.hpp"
#include "../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../Lib/Ecs/Components/Comp_Input.hpp"
#include "../../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Owner.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Network/Asio/AsioServer.hpp"
#include "../../Lib/Network/Protocol/BombermanPayloads.hpp"
#include "../../Lib/Network/Protocol/Packet.hpp"
#include "PlayerData.hpp"
#include "Systems/ServerContext.hpp"
#include "Systems/Sys_BombUpdate.hpp"
#include "Systems/Sys_ExplosionProcessing.hpp"
#include "Systems/Sys_GameRules.hpp"
#include "Systems/Sys_PlayerMovement.hpp"
#include "Systems/Sys_PowerupCollection.hpp"

#include <chrono>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace bomberman {

using GameState = system::GameState;

class BombermanGame : public network::AsioServer {
  public:
    BombermanGame();
    ~BombermanGame() override = default;

    void setExpectedPlayers(const std::vector<std::string> &playerNames);

    bool start(uint16_t port) override;
    void stop() override;
    bool isRunning() const override;

    void update(float deltaTime);

    GameState getState() const { return _context.gameState; }
    uint8_t getWinnerId() const { return _context.winnerId; }
    uint8_t getWinnerLives() const { return _context.winnerLives; }
    bool isTimeoutWin() const { return _context.isTimeoutWin; }

    using GameEndCallback =
        std::function<void(uint8_t winnerId, bool isTimeout, uint8_t winnerLives)>;
    void setGameEndCallback(GameEndCallback callback) { _gameEndCallback = callback; }

  protected:
    void onClientConnect(network::ClientId clientId) override;
    void onClientDisconnect(network::ClientId clientId) override;
    void onClientReceive(network::ClientId clientId, const network::Packet &packet) override;
    void onServerError(const std::string &error) override;

  private:
    void initializeMap();
    void registerComponents();
    void initializeSystems();

    size_t spawnPlayer(network::ClientId clientId, const std::string &name);
    size_t spawnBomb(uint8_t ownerId, uint8_t gridX, uint8_t gridY, uint8_t range);
    size_t spawnExplosion(uint8_t gridX, uint8_t gridY, uint8_t rangeUp, uint8_t rangeDown,
                          uint8_t rangeLeft, uint8_t rangeRight);

    void handlePlayerInput(network::ClientId clientId, network::Packet &packet);
    void handlePing(network::ClientId clientId, network::Packet &packet);

    void processPlaceBomb(size_t playerEntity);

    void runSystems();
    void processSystemRequests();
    void processDestroyRequests();

    // Network broadcasts
    void broadcastMapInit(network::ClientId clientId);
    void broadcastGameStart();
    void broadcastGameState();
    void broadcastPlayerState(size_t entityId);
    void broadcastBombSpawn(const system::BombSpawnRequest &req);
    void broadcastBombExplode(const system::BombExplodeRequest &req);
    void broadcastPlayerHit(const system::PlayerHitRequest &req);
    void broadcastPlayerEliminated(const system::PlayerEliminatedRequest &req);
    void broadcastWallDestroyed(const system::WallDestroyedRequest &req);
    void broadcastPowerupSpawn(const system::PowerupSpawnRequest &req);
    void broadcastPowerupCollected(const system::PowerupCollectedRequest &req);
    void broadcastGameEnd();

    network::Packet createPacket(network::bomberman::PacketType type);
    void sendPacket(network::ClientId clientId, const network::Packet &packet);
    void broadcastPacket(const network::Packet &packet);

    size_t findPlayerEntityByClientId(network::ClientId clientId) const;
    size_t findPlayerEntityByPlayerId(uint8_t playerId) const;
    PlayerData *getPlayerByClientId(network::ClientId clientId);
    PlayerData *getPlayerByPlayerId(uint8_t playerId);
    bool hasBombAt(uint8_t gridX, uint8_t gridY);

    // ECS
    Registry _registry;
    system::ServerContext _context;

    // Systems
    std::shared_ptr<system::PlayerMovement> _playerMovement;
    std::shared_ptr<system::BombUpdate> _bombUpdate;
    std::shared_ptr<system::ExplosionProcessing> _explosionProcessing;
    std::shared_ptr<system::PowerupCollection> _powerupCollection;
    std::shared_ptr<system::GameRules> _gameRules;

    // Player data (server-side, NOT in ECS)
    std::unordered_map<network::ClientId, PlayerData> _players;

    // Entity mappings
    std::unordered_map<network::ClientId, size_t> _clientToEntity;
    std::unordered_map<uint8_t, size_t> _playerIdToEntity;

    // Game state
    std::vector<std::string> _expectedPlayers;
    uint8_t _connectedPlayers = 0;
    uint8_t _nextPlayerId = 0;
    float _gameStateUpdateTimer = 0.0f;

    GameEndCallback _gameEndCallback;
    uint32_t _serverSequence = 0;
};

} // namespace bomberman

#endif
