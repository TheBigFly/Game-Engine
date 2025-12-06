#include "GameServer.hpp"

GameServer::GameServer(network::INetworkFactory& factory) {
    _network = factory.createServer();
    registerEcsComponents();

    _network->onConnect([this](network::ClientId clientId) {
        onClientConnect(clientId);
    });

    _network->onDisconnect([this](network::ClientId clientId) {
        onClientDisconnect(clientId);
    });

    _network->onReceive([this](network::ClientId clientId, const network::Packet& packet) {
        onPacketReceived(clientId, packet);
    });

    _network->onError([](const std::string& error) {
        std::cerr << "[Server] Network error: " << error << std::endl;
    });
}

void GameServer::registerEcsComponents() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Destructible>();
}

bool GameServer::start(uint16_t port) {
    if (_network->start(port)) {
        std::cout << "[Server] Started on port " << port << std::endl;
        return true;
    }
    return false;
}

void GameServer::stop() {
    _network->stop();
    std::cout << "[Server] Stopped" << std::endl;
}

bool GameServer::isRunning() const {
    return _network->isRunning();
}

size_t GameServer::getClientCount() const {
    return _network->getClientCount();
}

void GameServer::update(float deltaTime) {
    _network->poll();

    _registry.get_system_manager().run(_registry);

    _syncTimer += deltaTime;
    if (_syncTimer >= SYNC_INTERVAL) {
        syncPositionsToClients();
        _syncTimer = 0.0f;
    }
}

void GameServer::onClientConnect(network::ClientId clientId) {
    std::cout << "[Server] Client " << clientId << " connected" << std::endl;

    float spawnX = 100.0f;
    float spawnY = 100.0f + (clientId * 60.0f);

    uint32_t playerNetId = spawnNetworkEntity(
        spawnX, spawnY,
        network::payload::EntityType::PLAYER,
        0, 0,
        100
    );

    _playerNetworkIds[clientId] = playerNetId;

    auto ack = network::PacketBuilder::connectAck(clientId, 60);
    _network->send(clientId, ack);

    sendExistingEntitiesToClient(clientId);
}

void GameServer::onClientDisconnect(network::ClientId clientId) {
    std::cout << "[Server] Client " << clientId << " disconnected" << std::endl;

    auto it = _playerNetworkIds.find(clientId);
    if (it != _playerNetworkIds.end()) {
        destroyNetworkEntity(it->second);
        _playerNetworkIds.erase(it);
    }
}

void GameServer::onPacketReceived(network::ClientId clientId, const network::Packet& packet) {
    network::Packet pkt = packet;

    switch (pkt.getType()) {
        case network::PacketType::PLAYER_INPUT:
            handlePlayerInput(clientId, pkt);
            break;

        case network::PacketType::PING:
            handlePing(clientId, pkt);
            break;

        default:
            break;
    }
}

void GameServer::handlePlayerInput(network::ClientId clientId, network::Packet packet) {
    network::payload::PlayerInput input;
    packet >> input;

    uint32_t netId = getPlayerNetworkId(clientId);
    if (netId == 0) return;

    size_t entity = findEntityByNetworkId(netId);
    if (entity == SIZE_MAX) return;

    auto& velocities = _registry.get_components<ecs::component::Velocity>();
    if (velocities[entity].has_value()) {
        velocities[entity]->x = static_cast<float>(input.moveX) * PLAYER_SPEED;
        velocities[entity]->y = static_cast<float>(input.moveY) * PLAYER_SPEED;
    }

    if (input.shoot) {
        auto& positions = _registry.get_components<ecs::component::Position>();
        if (positions[entity].has_value()) {
            float missileX = positions[entity]->x + 20.0f;
            float missileY = positions[entity]->y;

            spawnNetworkEntity(
                missileX, missileY,
                network::payload::EntityType::PLAYER_MISSILE,
                MISSILE_SPEED, 0,
                1
            );
        }
    }
}

void GameServer::handlePing(network::ClientId clientId, network::Packet packet) {
    network::payload::Ping pingData;
    packet >> pingData;

    uint32_t serverTimestamp = static_cast<uint32_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()
        ).count()
    );

    auto pong = network::PacketBuilder::pong(pingData.timestamp, serverTimestamp);
    _network->send(clientId, pong);
}

void GameServer::syncPositionsToClients() {
    auto& positions = _registry.get_components<ecs::component::Position>();
    auto& velocities = _registry.get_components<ecs::component::Velocity>();
    auto& networkIds = _registry.get_components<ecs::component::NetworkId>();

    for (const auto& [netId, entity] : _networkToEntity) {
        if (!positions[entity].has_value() || !networkIds[entity].has_value()) {
            continue;
        }

        float vx = 0, vy = 0;
        if (velocities[entity].has_value()) {
            vx = velocities[entity]->x;
            vy = velocities[entity]->y;
        }

        auto packet = network::PacketBuilder::entityPosition(
            netId,
            positions[entity]->x,
            positions[entity]->y,
            vx,
            vy
        );

        _network->broadcast(packet);
    }
}

void GameServer::syncHealthToClients(uint32_t networkId) {
    size_t entity = findEntityByNetworkId(networkId);
    if (entity == SIZE_MAX) return;

    auto& healths = _registry.get_components<ecs::component::Health>();
    if (!healths[entity].has_value()) return;

    auto packet = network::PacketBuilder::entityHealth(
        networkId,
        healths[entity]->current,
        healths[entity]->max
    );

    _network->broadcast(packet);
}

void GameServer::sendExistingEntitiesToClient(network::ClientId clientId) {
    auto& positions = _registry.get_components<ecs::component::Position>();
    auto& velocities = _registry.get_components<ecs::component::Velocity>();
    auto& healths = _registry.get_components<ecs::component::Health>();

    for (const auto& [netId, entity] : _networkToEntity) {
        if (!positions[entity].has_value()) continue;

        float vx = 0, vy = 0;
        int32_t health = 100;

        if (velocities[entity].has_value()) {
            vx = velocities[entity]->x;
            vy = velocities[entity]->y;
        }

        if (healths[entity].has_value()) {
            health = healths[entity]->current;
        }

        network::payload::EntityType type = network::payload::EntityType::PLAYER;

        auto packet = network::PacketBuilder::entitySpawn(
            netId, type,
            positions[entity]->x,
            positions[entity]->y,
            vx, vy,
            health
        );

        _network->send(clientId, packet);
    }
}

uint32_t GameServer::spawnNetworkEntity(float x, float y,
                                         network::payload::EntityType type,
                                         float vx, float vy,
                                         int32_t health) {
    size_t entity = _registry.spawn_entity();
    uint32_t netId = _nextNetworkId++;

    _registry.add_component(entity, ecs::component::Position{x, y});
    _registry.add_component(entity, ecs::component::Velocity{vx, vy});
    _registry.add_component(entity, ecs::component::Health{health, health});
    _registry.add_component(entity, ecs::component::NetworkId{netId});

    switch (type) {
        case network::payload::EntityType::PLAYER_MISSILE:
        case network::payload::EntityType::ENEMY_MISSILE:
        case network::payload::EntityType::ENEMY_BASIC:
        case network::payload::EntityType::ENEMY_SHOOTER:
        case network::payload::EntityType::ENEMY_BOSS:
            _registry.add_component(entity, ecs::component::Destructible{});
            break;
        default:
            break;
    }

    _networkToEntity[netId] = entity;

    auto packet = network::PacketBuilder::entitySpawn(
        netId, type, x, y, vx, vy, health
    );
    _network->broadcast(packet);

    std::cout << "[Server] Spawned entity " << netId << std::endl;

    return netId;
}

void GameServer::destroyNetworkEntity(uint32_t networkId) {
    size_t entity = findEntityByNetworkId(networkId);
    if (entity == SIZE_MAX) return;

    auto packet = network::PacketBuilder::entityDestroy(networkId);
    _network->broadcast(packet);

    _registry.kill_entity(entity);
    _networkToEntity.erase(networkId);

    std::cout << "[Server] Destroyed entity " << networkId << std::endl;
}

size_t GameServer::findEntityByNetworkId(uint32_t networkId) const {
    auto it = _networkToEntity.find(networkId);
    if (it != _networkToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

uint32_t GameServer::getPlayerNetworkId(network::ClientId clientId) const {
    auto it = _playerNetworkIds.find(clientId);
    if (it != _playerNetworkIds.end()) {
        return it->second;
    }
    return 0;
}