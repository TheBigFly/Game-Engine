#ifndef BOMBERMAN_GAME_CLIENT_HPP
#define BOMBERMAN_GAME_CLIENT_HPP

// Lib/Ecs components
#include "../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_BombermanEntityType.hpp"
#include "../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../Lib/Ecs/Components/Comp_Lifetime.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_Owner.hpp"
#include "../../Lib/Ecs/Components/Comp_Position.hpp"
#include "../../Lib/Ecs/Components/Comp_Scrolling.hpp"
#include "../../Lib/Ecs/Components/Comp_TargetPosition.hpp"
#include "../../Lib/Ecs/Components/Comp_Velocity.hpp"
#include "../../Lib/Ecs/Components/Comp_Sound.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/Sys_Interpolation.hpp"
#include "../../Lib/Network/Asio/AsioClient.hpp"
#include "../../Lib/Network/Protocol/BombermanPayloads.hpp"
#include "../../Lib/Network/Protocol/Packet.hpp"
#include "Generate_Drawable.hpp"

#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace bomberman {

struct BombermanInputState {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
    bool placeBomb = false;
    bool dash = false;
};

// Client-side player data for HUD display (NOT an ECS component)
struct PlayerHudData {
    uint8_t maxBombs = 1;
    uint8_t activeBombs = 0;
    uint8_t bombRange = 1;
    uint8_t dashRange = 0;
    uint8_t lives = 3;
    bool isAlive = true;
    // Track individual powerup pickup counts for HUD icons
    uint8_t bombPowerupsCollected = 0;
    uint8_t rangePowerupsCollected = 0;
    uint8_t dashPowerupsCollected = 0;
};

class BombermanGameClient : public network::AsioClient {
  public:
    BombermanGameClient();
    ~BombermanGameClient() override;

    bool connect(const std::string &host, uint16_t port) override;

    void update(float deltaTime);

    void setInput(const BombermanInputState &input);
    const BombermanInputState &getInput() const { return _input; }

    using MapInitCallback = std::function<void(uint8_t width, uint8_t height,
                                               const network::bomberman::MapInit &map)>;
    using PlayerStateCallback = std::function<void(const network::bomberman::PlayerState &)>;
    using BombSpawnCallback = std::function<void(const network::bomberman::BombSpawn &)>;
    using BombExplodeCallback = std::function<void(const network::bomberman::BombExplode &, uint8_t ownerId)>;
    using PlayerHitCallback = std::function<void(uint8_t playerId, uint8_t remainingLives)>;
    using PlayerEliminatedCallback = std::function<void(uint8_t playerId)>;
    using WallDestroyedCallback = std::function<void(uint8_t gridX, uint8_t gridY, bool hasPowerup)>;
    using PowerupSpawnCallback = std::function<void(uint8_t gridX, uint8_t gridY)>;
    using PowerupCollectedCallback = std::function<void(uint8_t playerId, uint8_t newMaxBombs)>;
    using GameStateCallback = std::function<void(uint16_t remainingTime)>;
    using GameEndCallback = std::function<void(uint8_t winnerId, bool isTimeout, bool isDraw)>;
    using DisconnectCallback = std::function<void()>;

    void onMapInit(MapInitCallback cb) { _onMapInit = cb; }
    void onPlayerState(PlayerStateCallback cb) { _onPlayerState = cb; }
    void onBombSpawn(BombSpawnCallback cb) { _onBombSpawn = cb; }
    void onBombExplode(BombExplodeCallback cb) { _onBombExplode = cb; }
    void onPlayerHit(PlayerHitCallback cb) { _onPlayerHit = cb; }
    void onPlayerEliminated(PlayerEliminatedCallback cb) { _onPlayerEliminated = cb; }
    void onWallDestroyed(WallDestroyedCallback cb) { _onWallDestroyed = cb; }
    void onPowerupSpawn(PowerupSpawnCallback cb) { _onPowerupSpawn = cb; }
    void onPowerupCollected(PowerupCollectedCallback cb) { _onPowerupCollected = cb; }
    void onGameState(GameStateCallback cb) { _onGameState = cb; }
    void onGameEnd(GameEndCallback cb) { _onGameEnd = cb; }
    void setDisconnectCallback(DisconnectCallback cb) { _onDisconnect = cb; }

    Registry &getRegistry() { return _registry; }
    uint8_t getMyPlayerId() const { return _myPlayerId; }
    uint16_t getRemainingTime() const { return _remainingTime; }
    const network::bomberman::MapInit &getMap() const { return _map; }
    bool isMapInitialized() const { return _mapInitialized; }
    const std::unordered_map<uint8_t, PlayerHudData> &getPlayerHudData() const { return _playerHudData; }
    const PlayerHudData *getPlayerHudDataFor(uint8_t playerId) const {
        auto it = _playerHudData.find(playerId);
        return it != _playerHudData.end() ? &it->second : nullptr;
    }

    size_t findPlayerEntity(uint8_t playerId) const;
    size_t findBombEntity(uint16_t bombId) const;

  protected:
    void onUdpConnect() override;
    void onUdpDisconnect() override;
    void onUdpReceive(const network::Packet &packet) override;
    void onUdpError(const std::string &error) override;

  private:
    void handleConnectAck(network::Packet &packet);
    void handleMapInit(network::Packet &packet);
    void handleGameStart(network::Packet &packet);
    void handlePlayerState(network::Packet &packet);
    void handleBombSpawn(network::Packet &packet);
    void handleBombExplode(network::Packet &packet);
    void handlePlayerHit(network::Packet &packet);
    void handlePlayerEliminated(network::Packet &packet);
    void handleWallDestroyed(network::Packet &packet);
    void handlePowerupSpawn(network::Packet &packet);
    void handlePowerupCollected(network::Packet &packet);
    void handleGameState(network::Packet &packet);
    void handleGameEnd(network::Packet &packet);
    void handlePong(network::Packet &packet);

    void sendInput();
    void sendPing();

    void registerEcsComponents();
    network::Packet createPacket(network::bomberman::PacketType type);

    size_t createPlayerEntity(uint8_t playerId, uint8_t gridX, uint8_t gridY);
    size_t createBombEntity(uint16_t bombId, uint8_t ownerId, uint8_t gridX, uint8_t gridY);
    size_t createExplosionEntity(uint8_t gridX, uint8_t gridY, uint8_t rangeUp, uint8_t rangeDown,
                                  uint8_t rangeLeft, uint8_t rangeRight);
    size_t createWallEntity(uint8_t gridX, uint8_t gridY, bool isDestructible);
    size_t createPowerupEntity(uint8_t gridX, uint8_t gridY, uint8_t powerupType = 0);
    size_t createFloorEntity(uint8_t gridX, uint8_t gridY);
    void createMapEntities();
    void updateExplosions(float deltaTime);
    void destroyEntity(size_t entityId);
    size_t findWallEntity(uint8_t gridX, uint8_t gridY) const;
    size_t findPowerupEntity(uint8_t gridX, uint8_t gridY) const;

    float getGridOffsetX() const;
    float getGridOffsetY() const;

    static constexpr float CELL_SIZE = 40.0f;
    static constexpr float HUD_HEIGHT = 82.0f;
    static constexpr float SCREEN_WIDTH = 800.0f;
    static constexpr float SCREEN_HEIGHT = 600.0f;

    Registry _registry;
    Generate_Drawable _drawableGenerator;
    std::shared_ptr<ecs::system::Interpolation> _interpolation;

    network::bomberman::MapInit _map;
    bool _mapInitialized = false;

    std::unordered_map<uint8_t, size_t> _playerToEntity;
    std::unordered_map<uint16_t, size_t> _bombToEntity;
    std::unordered_map<uint16_t, uint8_t> _bombToOwner;  // Track bomb ownership for flash effects
    std::vector<size_t> _explosionEntities;
    std::map<std::pair<uint8_t, uint8_t>, size_t> _wallEntities;
    std::map<std::pair<uint8_t, uint8_t>, size_t> _powerupEntities;
    std::unordered_map<uint8_t, PlayerHudData> _playerHudData;  // For HUD display

    uint8_t _myPlayerId = 0;
    uint16_t _remainingTime = 180;

    BombermanInputState _input;
    BombermanInputState _lastSentInput;
    uint32_t _inputSequence = 0;

    float _inputTimer = 0.0f;
    float _pingTimer = 0.0f;
    static constexpr float INPUT_SEND_INTERVAL = 0.033f;
    static constexpr float PING_INTERVAL = 1.0f;

    MapInitCallback _onMapInit;
    PlayerStateCallback _onPlayerState;
    BombSpawnCallback _onBombSpawn;
    BombExplodeCallback _onBombExplode;
    PlayerHitCallback _onPlayerHit;
    PlayerEliminatedCallback _onPlayerEliminated;
    WallDestroyedCallback _onWallDestroyed;
    PowerupSpawnCallback _onPowerupSpawn;
    PowerupCollectedCallback _onPowerupCollected;
    GameStateCallback _onGameState;
    GameEndCallback _onGameEnd;
    DisconnectCallback _onDisconnect;
};

} // namespace bomberman

#endif
