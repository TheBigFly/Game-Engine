#ifndef GAME_SERVER_HPP
#define GAME_SERVER_HPP

#include "../Network/Interface/IServer.hpp"
#include "../Network/Interface/NetworkFactory.hpp"
#include "../Network/Protocol/Packet.hpp"
#include "../Network/Protocol/PacketBuilder.hpp"
#include "../Network/Protocol/PayloadTypes.hpp"

#include "../Ecs/Registry/Registry.hpp"
#include "../Ecs/Components/Comp_Position.hpp"
#include "../Ecs/Components/Comp_Velocity.hpp"
#include "../Ecs/Components/Comp_Health.hpp"
#include "../Ecs/Components/Comp_NetworkId.hpp"
#include "../Ecs/Components/Comp_Destructible.hpp"

#include <unordered_map>
#include <memory>
#include <string>
#include <iostream>
#include <chrono>

class GameServer {
public:
    GameServer(network::INetworkFactory& factory);
    ~GameServer() = default;

    bool start(uint16_t port);
    void stop();
    bool isRunning() const;

    void update(float deltaTime);

    uint32_t spawnNetworkEntity(float x, float y,
                                 network::payload::EntityType type,
                                 float vx = 0, float vy = 0,
                                 int32_t health = 100);

    void destroyNetworkEntity(uint32_t networkId);

    Registry& getRegistry() { return _registry; }
    size_t getClientCount() const;

private:
    void onClientConnect(network::ClientId clientId);
    void onClientDisconnect(network::ClientId clientId);
    void onPacketReceived(network::ClientId clientId, const network::Packet& packet);

    void handlePlayerInput(network::ClientId clientId, network::Packet packet);
    void handlePing(network::ClientId clientId, network::Packet packet);

    void syncPositionsToClients();
    void syncHealthToClients(uint32_t networkId);
    void sendExistingEntitiesToClient(network::ClientId clientId);

    size_t findEntityByNetworkId(uint32_t networkId) const;
    uint32_t getPlayerNetworkId(network::ClientId clientId) const;
    void registerEcsComponents();

    network::IServerPtr _network;
    Registry _registry;

    std::unordered_map<uint32_t, size_t> _networkToEntity;
    std::unordered_map<network::ClientId, uint32_t> _playerNetworkIds;

    uint32_t _nextNetworkId = 1;

    float _syncTimer = 0.0f;
    static constexpr float SYNC_INTERVAL = 0.05f;
    static constexpr float PLAYER_SPEED = 5.0f;
    static constexpr float MISSILE_SPEED = 10.0f;
};

#endif