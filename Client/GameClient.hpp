#ifndef GAME_CLIENT_HPP
#define GAME_CLIENT_HPP

#include "../Network/Interface/IClient.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "../Network/Protocol/Packet.hpp"
#include "../Network/Protocol/PacketBuilder.hpp"
#include "../Network/Protocol/PayloadTypes.hpp"

#include "../Ecs/Components/Comp_Drawable.hpp"
#include "../Ecs/Components/Comp_Health.hpp"
#include "../Ecs/Components/Comp_NetworkId.hpp"
#include "../Ecs/Components/Comp_Position.hpp"
#include "../Ecs/Components/Comp_Velocity.hpp"
#include "../Ecs/Registry/Registry.hpp"

#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>

struct InputState {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
    bool shoot = false;
};

class GameClient : public network::IClient {
  public:
    GameClient(network::INetworkFactory &factory);
    ~GameClient() override;

    // IClient interface implementation
    bool connect(const std::string &host, uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;
    void send(const network::Packet &packet) override;
    void poll() override;
    void onReceive(ReceiveCallback callback) override;
    void onConnect(ConnectCallback callback) override;
    void onDisconnect(DisconnectCallback callback) override;
    void onError(ErrorCallback callback) override;
    uint32_t getClientId() const override;
    uint32_t getPing() const override;

    // Game-specific methods
    void update(float deltaTime);

    void setInput(const InputState &input);
    const InputState &getInput() const { return _input; }

    using EntitySpawnCallback =
        std::function<void(uint32_t, network::payload::EntityType, float, float)>;
    using EntityDestroyCallback = std::function<void(uint32_t)>;
    using ScoreUpdateCallback = std::function<void(uint32_t, int32_t)>;
    using GameEndCallback = std::function<void(bool, int32_t)>;

    void onEntitySpawn(EntitySpawnCallback cb) { _onEntitySpawn = cb; }
    void onEntityDestroy(EntityDestroyCallback cb) { _onEntityDestroy = cb; }
    void onScoreUpdate(ScoreUpdateCallback cb) { _onScoreUpdate = cb; }
    void onGameEnd(GameEndCallback cb) { _onGameEnd = cb; }

    Registry &getRegistry() { return _registry; }
    uint32_t getMyNetworkId() const { return _myNetworkId; }

  private:
    void onConnected();
    void onDisconnected();
    void onPacketReceived(const network::Packet &packet);

    void handleConnectAck(network::Packet packet);
    void handleEntitySpawn(network::Packet packet);
    void handleEntityDestroy(network::Packet packet);
    void handleEntityPosition(network::Packet packet);
    void handleEntityHealth(network::Packet packet);
    void handleScoreUpdate(network::Packet packet);
    void handleGameEnd(network::Packet packet);

    void sendInput();

    size_t findEntityByNetworkId(uint32_t networkId) const;
    size_t createLocalEntity(const network::payload::EntitySpawn &data);
    void registerEcsComponents();
    std::string getSpriteForType(network::payload::EntityType type) const;

    network::IClientPtr _network;
    Registry _registry;

    std::unordered_map<uint32_t, size_t> _networkToEntity;

    uint32_t _myClientId = 0;
    uint32_t _myNetworkId = 0;

    InputState _input;
    InputState _lastSentInput;
    uint32_t _inputSequence = 0;

    float _inputTimer = 0.0f;
    static constexpr float INPUT_SEND_INTERVAL = 0.016f;

    EntitySpawnCallback _onEntitySpawn;
    EntityDestroyCallback _onEntityDestroy;
    ScoreUpdateCallback _onScoreUpdate;
    GameEndCallback _onGameEnd;

    // IClient callbacks (external)
    ReceiveCallback _externalReceiveCallback;
    ConnectCallback _externalConnectCallback;
    DisconnectCallback _externalDisconnectCallback;
    ErrorCallback _externalErrorCallback;
};

#endif