#ifndef GAME_CLIENT_HPP
#define GAME_CLIENT_HPP

#include "Ecs/Components/Comp_Drawable.hpp"
#include "Ecs/Components/Comp_Health.hpp"
#include "Ecs/Components/Comp_NetworkId.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "Ecs/Components/Comp_Scrolling.hpp"
#include "Ecs/Components/Comp_Sound.hpp"
#include "Ecs/Components/Comp_TargetPosition.hpp"
#include "Ecs/Components/Comp_Velocity.hpp"
#include "Ecs/Registry/Registry.hpp"
#include "Ecs/Systems/Sys_Extrapolation.hpp"
#include "Ecs/Systems/Sys_Interpolation.hpp"
#include "Generate_Drawable.hpp"
#include "Network/Asio/AsioClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "Network/Protocol/Packet.hpp"
#include "Network/Protocol/PacketBuilder.hpp"
#include "Network/Protocol/PayloadTypes.hpp"

#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

struct InputState {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
    bool shoot = false;
    bool attachPod = false;
};

class GameClient : public network::AsioClient {
  public:
    explicit GameClient(network::INetworkFactory &factory);
    ~GameClient() override;

    bool connect(const std::string &host, uint16_t port) override;

    void update(float deltaTime);

    void setInput(const InputState &input);
    const InputState &getInput() const { return _input; }

    using EntitySpawnCallback =
        std::function<void(uint32_t, network::payload::EntityType, float, float)>;
    using EntityDestroyCallback = std::function<void(uint32_t)>;
    using ScoreUpdateCallback = std::function<void(uint32_t, int32_t)>;
    using GameEndCallback =
        std::function<void(bool, int32_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, bool,
                           uint32_t, float)>; // Added: isEndless, waveReached, survivalTime
    using DisconnectCallback = std::function<void()>;
    using LevelTransitionCallback =
        std::function<void(uint8_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t)>;
    using ReadyStatusCallback = std::function<void(uint8_t, uint8_t, bool, bool, bool, bool)>;
    using GameStartCallback = std::function<void(uint8_t)>;
    using RespawnCountdownCallback = std::function<void(float, float)>;
    using EndlessInfoCallback = std::function<void(uint32_t, float, float, bool)>;

    void onEntitySpawn(EntitySpawnCallback cb) { _onEntitySpawn = cb; }
    void onEntityDestroy(EntityDestroyCallback cb) { _onEntityDestroy = cb; }
    void onScoreUpdate(ScoreUpdateCallback cb) { _onScoreUpdate = cb; }
    void onGameEnd(GameEndCallback cb) { _onGameEnd = cb; }
    void onDisconnect(DisconnectCallback cb) { _onDisconnect = cb; }
    void onLevelTransition(LevelTransitionCallback cb) { _onLevelTransition = cb; }
    void onReadyStatus(ReadyStatusCallback cb) { _onReadyStatus = cb; }
    void onGameStart(GameStartCallback cb) { _onGameStart = cb; }
    void onRespawnCountdown(RespawnCountdownCallback cb) { _onRespawnCountdown = cb; }
    void onEndlessInfo(EndlessInfoCallback cb) { _onEndlessInfo = cb; }

    void sendReady(bool ready);
    void sendLeave();

    Registry &getRegistry() { return _registry; }
    uint32_t getMyNetworkId() const { return _myNetworkId; }

  protected:
    void onUdpConnect() override;
    void onUdpDisconnect() override;
    void onUdpReceive(const network::Packet &packet) override;
    void onUdpError(const std::string &error) override;

  private:
    void handleConnectAck(network::Packet packet);
    void handleEntitySpawn(network::Packet packet);
    void handleEntityDestroy(network::Packet packet);
    void handleEntityPosition(network::Packet packet);
    void handleEntityHealth(network::Packet packet);
    void handleScoreUpdate(network::Packet packet);
    void handleGameEnd(network::Packet packet);
    void handleWorldUpdate(network::Packet packet);
    void handleLevelTransition(network::Packet packet);
    void handleReadyStatus(network::Packet packet);
    void handleGameStart(network::Packet packet);
    void handleRespawnCountdown(network::Packet packet);
    void handleEndlessInfo(network::Packet packet);

    void sendInput();

    size_t findEntityByNetworkId(uint32_t networkId) const;
    size_t createLocalEntity(const network::payload::EntitySpawn &data);
    void registerEcsComponents();
    std::string getSpriteForType(network::payload::EntityType type) const;
    bool isSequenceNewer(uint32_t incoming, uint32_t last);

    network::IClientPtr _network;
    Registry _registry;
    ecs::component::Generate_Drawable _generator;
    std::shared_ptr<ecs::system::Interpolation> _interpolation;
    std::shared_ptr<ecs::system::Extrapolation> _extrapolation;

    std::unordered_map<uint32_t, size_t> _networkToEntity;
    std::unordered_map<uint32_t, network::payload::EntityType> _networkToType;

    uint32_t _myNetworkId = 0;

    InputState _input;
    InputState _lastSentInput;
    uint32_t _inputSequence = 0;

    float _inputTimer = 0.0f;
    static constexpr float INPUT_SEND_INTERVAL = 0.016f;

    std::unordered_map<uint32_t, uint32_t> _lastEntityUpdateSequence;
    std::unordered_map<uint32_t, uint32_t> _lastHealthSequence;
    std::unordered_map<uint32_t, uint32_t> _lastScoreSequence;
    std::unordered_map<uint32_t, uint32_t> _lastLifeCycleSequence;

    EntitySpawnCallback _onEntitySpawn;
    EntityDestroyCallback _onEntityDestroy;
    ScoreUpdateCallback _onScoreUpdate;
    GameEndCallback _onGameEnd;
    DisconnectCallback _onDisconnect;
    LevelTransitionCallback _onLevelTransition;
    ReadyStatusCallback _onReadyStatus;
    GameStartCallback _onGameStart;
    RespawnCountdownCallback _onRespawnCountdown;
    EndlessInfoCallback _onEndlessInfo;
};

#endif