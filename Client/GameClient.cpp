#include "GameClient.hpp"

GameClient::GameClient(network::INetworkFactory &factory) {
    registerEcsComponents();

    _interpolation = std::make_shared<ecs::system::Interpolation>();
    _extrapolation = std::make_shared<ecs::system::Extrapolation>();
    _registry.get_system_manager().add_system(_interpolation);
    _registry.get_system_manager().add_system(_extrapolation);
}

GameClient::~GameClient() {
    if (isConnected()) {
        disconnect();
    }
}

void GameClient::registerEcsComponents() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Drawable>();
    _registry.register_component<ecs::component::Sound>();
    _registry.register_component<ecs::component::Scrolling>();
    _registry.register_component<ecs::component::TargetPosition>();
}

bool GameClient::connect(const std::string &host, uint16_t port) {
    std::cout << "[Client] Connecting to " << host << ":" << port << std::endl;
    return network::AsioClient::connect(host, port);
}

void GameClient::update(float deltaTime) {
    this->poll();

    _inputTimer += deltaTime;
    if (_inputTimer >= INPUT_SEND_INTERVAL) {
        sendInput();
        _inputTimer = 0.0f;
    }

    _interpolation->setDeltaTime(deltaTime);
    _extrapolation->setDeltaTime(deltaTime);
    _registry.get_system_manager().run(_registry);
}

void GameClient::setInput(const InputState &input) { _input = input; }

void GameClient::sendInput() {
    if (!isConnected() || _myNetworkId == 0)
        return;

    int8_t moveX = static_cast<int8_t>(_input.right) - static_cast<int8_t>(_input.left);
    int8_t moveY = static_cast<int8_t>(_input.down) - static_cast<int8_t>(_input.up);

    auto packet = network::PacketBuilder::playerInput(_myNetworkId, moveX, moveY, _input.shoot,
                                                      ++_inputSequence);
    this->send(packet);
    _lastSentInput = _input;
}

void GameClient::onUdpConnect() {
    std::cout << "[Client] Connected callback fired" << std::endl;
    network::AsioClient::onUdpConnect();
}

void GameClient::onUdpDisconnect() {
    std::cout << "[Client] Disconnected" << std::endl;
    _networkToEntity.clear();
    _lastEntityUpdateSequence.clear();
    _lastHealthSequence.clear();
    _lastScoreSequence.clear();
    _lastLifeCycleSequence.clear();
    _myNetworkId = 0;
    network::AsioClient::onUdpDisconnect();
    if (_onDisconnect) {
        _onDisconnect();
    }
}

void GameClient::onUdpError(const std::string &error) {
    std::cerr << "[Client] Network error: " << error << std::endl;
    network::AsioClient::onUdpError(error);
}

void GameClient::onUdpReceive(const network::Packet &packet) {
    network::AsioClient::onUdpReceive(packet);

    network::Packet pkt = packet;

    switch (pkt.getType()) {
        case network::PacketType::CONNECT_ACK:
            handleConnectAck(pkt);
            break;
        case network::PacketType::ENTITY_SPAWN:
            handleEntitySpawn(pkt);
            break;
        case network::PacketType::ENTITY_DESTROY:
            handleEntityDestroy(pkt);
            break;
        case network::PacketType::ENTITY_POSITION:
            handleEntityPosition(pkt);
            break;
        case network::PacketType::ENTITY_HEALTH:
            handleEntityHealth(pkt);
            break;
        case network::PacketType::SCORE_UPDATE:
            handleScoreUpdate(pkt);
            break;
        case network::PacketType::GAME_END:
            handleGameEnd(pkt);
            break;
        case network::PacketType::WORLD_UPDATE:
            handleWorldUpdate(pkt);
            break;
        default:
            break;
    }
}

void GameClient::handleConnectAck(network::Packet packet) {
    network::payload::ConnectAck ack;
    packet >> ack;

    std::cout << "[Client] Connect Ack. ClientId: " << ack.clientId << std::endl;
}

void GameClient::handleEntitySpawn(network::Packet packet) {
    uint32_t sequence = packet.getSequence();
    network::payload::EntitySpawn data;
    packet >> data;

    if (_lastLifeCycleSequence.find(data.entityId) != _lastLifeCycleSequence.end()) {
        uint32_t last = _lastLifeCycleSequence[data.entityId];
        if (!isSequenceNewer(sequence, last)) {
            return;
        }
    }
    _lastLifeCycleSequence[data.entityId] = sequence;

    std::cout << "[Client] Entity spawn: " << data.entityId << std::endl;

    if (_myNetworkId == 0 && data.type == network::payload::EntityType::PLAYER) {
        _myNetworkId = data.entityId;
        std::cout << "[Client] This is my player! NetworkId: " << _myNetworkId << std::endl;
    }

    createLocalEntity(data);

    if (_onEntitySpawn) {
        _onEntitySpawn(data.entityId, data.type, data.x, data.y);
    }
}

void GameClient::handleEntityDestroy(network::Packet packet) {
    uint32_t sequence = packet.getSequence();
    network::payload::EntityDestroy data;
    packet >> data;

    if (_lastLifeCycleSequence.find(data.entityId) != _lastLifeCycleSequence.end()) {
        uint32_t last = _lastLifeCycleSequence[data.entityId];
        if (!isSequenceNewer(sequence, last)) {
            return;
        }
    }
    _lastLifeCycleSequence[data.entityId] = sequence;
    size_t entity = findEntityByNetworkId(data.entityId);
    if (entity != SIZE_MAX) {
        std::cout << "[Client] Entity destroy: " << data.entityId << " (local: " << entity << ")"
                  << std::endl;
        _registry.kill_entity(entity);
        _networkToEntity.erase(data.entityId);
    }

    if (_onEntityDestroy) {
        _onEntityDestroy(data.entityId);
    }
}

void GameClient::handleEntityPosition(network::Packet packet) {
    uint32_t sequence = packet.getSequence();
    network::payload::EntityPosition data;
    packet >> data;

    if (_lastEntityUpdateSequence.find(data.entityId) != _lastEntityUpdateSequence.end()) {
        uint32_t last = _lastEntityUpdateSequence[data.entityId];
        if (!isSequenceNewer(sequence, last)) {
            return;
        }
    }
    _lastEntityUpdateSequence[data.entityId] = sequence;

    _lastEntityUpdateSequence[data.entityId] = sequence;

    size_t entity = findEntityByNetworkId(data.entityId);
    if (entity == SIZE_MAX)
        return;

    auto &positions = _registry.get_components<ecs::component::Position>();
    auto &velocities = _registry.get_components<ecs::component::Velocity>();
    auto &targetPositions = _registry.get_components<ecs::component::TargetPosition>();

    if (entity < targetPositions.size() && targetPositions[entity].has_value()) {
        targetPositions[entity]->x = data.x;
        targetPositions[entity]->y = data.y;
    } else if (entity < positions.size() && positions[entity].has_value()) {
        positions[entity]->x = data.x;
        positions[entity]->y = data.y;
    }

    if (entity < velocities.size() && velocities[entity].has_value()) {
        velocities[entity]->x = data.velocityX;
        velocities[entity]->y = data.velocityY;
    }
}

void GameClient::handleEntityHealth(network::Packet packet) {
    network::payload::EntityHealth data;
    packet >> data;

    size_t entity = findEntityByNetworkId(data.entityId);
    if (entity == SIZE_MAX)
        return;

    auto &healths = _registry.get_components<ecs::component::Health>();

    if (entity < healths.size() && healths[entity].has_value()) {
        healths[entity]->current = data.currentHealth;
        healths[entity]->max = data.maxHealth;
    }
}

void GameClient::handleScoreUpdate(network::Packet packet) {
    network::payload::ScoreUpdate data;
    packet >> data;

    std::cout << "[Client] Score: " << data.score << std::endl;

    if (_onScoreUpdate) {
        _onScoreUpdate(data.playerId, data.score);
    }
}

void GameClient::handleGameEnd(network::Packet packet) {
    network::payload::GameEnd data;
    packet >> data;

    std::cout << "[Client] Game ended! Victory: " << (data.victory ? "YES" : "NO") << std::endl;

    if (_onGameEnd) {
        _onGameEnd(data.victory, data.finalScore);
    }
}

void GameClient::handleWorldUpdate(network::Packet packet) {
    uint32_t sequence = packet.getSequence();

    network::payload::WorldUpdateHeader header;
    packet >> header;

    auto &positions = _registry.get_components<ecs::component::Position>();
    auto &targetPositions = _registry.get_components<ecs::component::TargetPosition>();
    auto &velocities = _registry.get_components<ecs::component::Velocity>();

    for (uint8_t i = 0; i < header.entityCount; ++i) {
        network::payload::WorldUpdateEntry entry;
        packet >> entry;

        // Check sequence for this entity to discard out-of-order packets
        auto seqIt = _lastEntityUpdateSequence.find(entry.entityId);
        if (seqIt != _lastEntityUpdateSequence.end()) {
            if (sequence <= seqIt->second && seqIt->second != 0) {
                continue;
            }
        }
        _lastEntityUpdateSequence[entry.entityId] = sequence;

        size_t entity = findEntityByNetworkId(entry.entityId);
        if (entity == SIZE_MAX)
            continue;

        if (entity < targetPositions.size() && targetPositions[entity].has_value()) {
            targetPositions[entity]->x = entry.x;
            targetPositions[entity]->y = entry.y;
        } else if (entity < positions.size() && positions[entity].has_value()) {
            positions[entity]->x = entry.x;
            positions[entity]->y = entry.y;
        }

        if (entity < velocities.size() && velocities[entity].has_value()) {
            velocities[entity]->x = entry.velocityX;
            velocities[entity]->y = entry.velocityY;
        }
    }
}

size_t GameClient::findEntityByNetworkId(uint32_t networkId) const {
    auto it = _networkToEntity.find(networkId);
    if (it != _networkToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

size_t GameClient::createLocalEntity(const network::payload::EntitySpawn &data) {
    if (findEntityByNetworkId(data.entityId) != SIZE_MAX) {
        return findEntityByNetworkId(data.entityId);
    }

    size_t entity = _registry.spawn_entity();

    _registry.add_component(entity, ecs::component::Position{data.x, data.y});
    _registry.add_component(entity, ecs::component::Velocity{data.velocityX, data.velocityY});
    _registry.add_component(entity, ecs::component::Health{data.health, data.health});
    _registry.add_component(entity, ecs::component::NetworkId{data.entityId});

    bool needsInterpolation = (data.type != network::payload::EntityType::PLAYER_MISSILE &&
                               data.type != network::payload::EntityType::ENEMY_LASER &&
                               data.type != network::payload::EntityType::ENEMY_MISSILE);
    if (needsInterpolation) {
        _registry.add_component(entity, ecs::component::TargetPosition{data.x, data.y});
    }

    std::string sprite = getSpriteForType(data.type);
    switch (data.type) {
        case network::payload::EntityType::PLAYER: {
            int playerIndex = static_cast<int>((data.y - 150.0f) / 100.0f) % 4;
            switch (playerIndex) {
                case 0:
                    _registry.add_component(entity, _generator.Generate_Player1());
                    break;
                case 1:
                    _registry.add_component(entity, _generator.Generate_Player2());
                    break;
                case 2:
                    _registry.add_component(entity, _generator.Generate_Player3());
                    break;
                case 3:
                    _registry.add_component(entity, _generator.Generate_Player4());
                    break;
            }
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        }
        case network::payload::EntityType::PLAYER_MISSILE:
            _registry.add_component(entity, _generator.Generate_Lazer());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::EntityType::PLAYER_LASER});
            break;
        case network::payload::EntityType::ENEMY_LASER:
            _registry.add_component(entity, _generator.Generate_Lazer());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::EntityType::PLAYER_LASER});
            break;
        case network::payload::EntityType::ENEMY_MISSILE:
            _registry.add_component(entity, _generator.Generate_Lazer());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::EntityType::PLAYER_LASER});
            break;
        case network::payload::EntityType::ENEMY_BASIC:
            _registry.add_component(entity, _generator.Generate_BasicEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_BOSS:
            _registry.add_component(entity, _generator.Generate_BossEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_TANK:
            _registry.add_component(entity, _generator.Generate_TankEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_FAST:
            _registry.add_component(entity, _generator.Generate_FastEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_SHOOTER:
            _registry.add_component(entity, _generator.Generate_ShootEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::WALL:
            _registry.add_component(entity, _generator.Generate_Wall(data.width, data.height));
            break;
        case network::payload::EntityType::OBSTACLE:
            _registry.add_component(entity, _generator.Generate_Obstacle(data.width, data.height));
            break;
        case network::payload::EntityType::POWERUP_HEALTH:
            _registry.add_component(entity, _generator.Generate_PowerUpHealth());
            break;
        case network::payload::EntityType::POWERUP_WEAPON:
            _registry.add_component(entity, _generator.Generate_PowerUpWeapon());
            break;
        default:
            break;
    }
    std::cout << "[GameClient] Created entity " << data.entityId << " at (" << data.x << ","
              << data.y << ") with sprite: " << sprite << std::endl;

    _networkToEntity[data.entityId] = entity;

    return entity;
}

std::string GameClient::getSpriteForType(network::payload::EntityType type) const {
    switch (type) {
        case network::payload::EntityType::PLAYER:
            return "player.png";
        case network::payload::EntityType::PLAYER_MISSILE:
            return "missile.png";
        case network::payload::EntityType::ENEMY_BASIC:
            return "enemy.png";
        case network::payload::EntityType::ENEMY_BOSS:
            return "boss.png";
        case network::payload::EntityType::ENEMY_FAST:
            return "fast_enemy.png";
        case network::payload::EntityType::ENEMY_TANK:
            return "tank_enemy.png";
        case network::payload::EntityType::ENEMY_SHOOTER:
            return "shooter_enemy.png";
        case network::payload::EntityType::WALL:
            return "wall.png";
        case network::payload::EntityType::OBSTACLE:
            return "obstacle.png";
        case network::payload::EntityType::POWERUP_HEALTH:
            return "powerup_health.png";
        case network::payload::EntityType::POWERUP_WEAPON:
            return "powerup_weapon.png";
        default:
            return "";
    }
}

bool GameClient::isSequenceNewer(uint32_t incoming, uint32_t last) {
    const uint32_t HALF_RANGE = 2147483648;
    return (incoming != last) && ((incoming - last) < HALF_RANGE);
}
