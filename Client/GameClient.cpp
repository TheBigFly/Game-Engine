#include "GameClient.hpp"

GameClient::GameClient(network::INetworkFactory &factory) {
    _network = factory.createClient();
    registerEcsComponents();

    _network->onConnect([this]() { onConnected(); });

    _network->onDisconnect([this]() { onDisconnected(); });

    _network->onReceive([this](const network::Packet &packet) { onPacketReceived(packet); });

    _network->onError([this](const std::string &error) {
        std::cerr << "[Client] Network error: " << error << std::endl;
        if (_externalErrorCallback) {
            _externalErrorCallback(error);
        }
    });
}

GameClient::~GameClient() { disconnect(); }

void GameClient::registerEcsComponents() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Drawable>();
}

bool GameClient::connect(const std::string &host, uint16_t port) {
    std::cout << "[Client] Connecting to " << host << ":" << port << std::endl;

    if (!_network->connect(host, port)) {
        return false;
    }

    return true;
}

void GameClient::disconnect() { _network->disconnect(); }

bool GameClient::isConnected() const { return _network->isConnected(); }

void GameClient::send(const network::Packet &packet) {
    if (_network) {
        _network->send(packet);
    }
}

void GameClient::poll() {
    if (_network) {
        _network->poll();
    }
}

void GameClient::onReceive(ReceiveCallback callback) {
    _externalReceiveCallback = callback;
}

void GameClient::onConnect(ConnectCallback callback) {
    _externalConnectCallback = callback;
}

void GameClient::onDisconnect(DisconnectCallback callback) {
    _externalDisconnectCallback = callback;
}

void GameClient::onError(ErrorCallback callback) {
    _externalErrorCallback = callback;
}

uint32_t GameClient::getClientId() const {
    return _myClientId;
}

uint32_t GameClient::getPing() const {
    if (_network) {
        return _network->getPing();
    }
    return 0;
}

void GameClient::update(float deltaTime) {
    _network->poll();

    _inputTimer += deltaTime;
    if (_inputTimer >= INPUT_SEND_INTERVAL) {
        sendInput();
        _inputTimer = 0.0f;
    }

    _registry.get_system_manager().run(_registry);
}

void GameClient::setInput(const InputState &input) { _input = input; }

void GameClient::sendInput() {
    if (!isConnected() || _myNetworkId == 0)
        return;

    int8_t moveX = static_cast<int8_t>(_input.right) - static_cast<int8_t>(_input.left);
    int8_t moveY = static_cast<int8_t>(_input.down) - static_cast<int8_t>(_input.up);

    if (moveX != 0 || moveY != 0 || _input.shoot) {
        std::cout << "[GameClient] Sending input: moveX=" << (int)moveX << " moveY=" << (int)moveY
                  << " shoot=" << _input.shoot << std::endl;
    }

    auto packet = network::PacketBuilder::playerInput(_myNetworkId, moveX, moveY, _input.shoot,
                                                      _inputSequence++);

    _network->send(packet);
    _lastSentInput = _input;
}

void GameClient::onConnected() {
    std::cout << "[Client] Connected callback fired" << std::endl;
    if (_externalConnectCallback) {
        _externalConnectCallback();
    }
}

void GameClient::onDisconnected() {
    std::cout << "[Client] Disconnected" << std::endl;

    _networkToEntity.clear();
    _myNetworkId = 0;
    _myClientId = 0;

    if (_externalDisconnectCallback) {
        _externalDisconnectCallback();
    }
}

void GameClient::onPacketReceived(const network::Packet &packet) {
    // Propagate to external callback if set
    if (_externalReceiveCallback) {
        _externalReceiveCallback(packet);
    }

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

        default:
            break;
    }
}

void GameClient::handleConnectAck(network::Packet packet) {
    network::payload::ConnectAck ack;
    packet >> ack;

    _myClientId = ack.clientId;
    std::cout << "[Client] My ClientId: " << _myClientId << std::endl;
}

void GameClient::handleEntitySpawn(network::Packet packet) {
    network::payload::EntitySpawn data;
    packet >> data;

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
    network::payload::EntityDestroy data;
    packet >> data;

    std::cout << "[Client] Entity destroy: " << data.entityId << std::endl;

    size_t entity = findEntityByNetworkId(data.entityId);
    if (entity != SIZE_MAX) {
        _registry.kill_entity(entity);
        _networkToEntity.erase(data.entityId);
    }

    if (_onEntityDestroy) {
        _onEntityDestroy(data.entityId);
    }
}

void GameClient::handleEntityPosition(network::Packet packet) {
    network::payload::EntityPosition data;
    packet >> data;

    size_t entity = findEntityByNetworkId(data.entityId);
    if (entity == SIZE_MAX)
        return;

    auto &positions = _registry.get_components<ecs::component::Position>();
    auto &velocities = _registry.get_components<ecs::component::Velocity>();

    if (positions[entity].has_value()) {
        positions[entity]->x = data.x;
        positions[entity]->y = data.y;
    }

    if (velocities[entity].has_value()) {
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

    if (healths[entity].has_value()) {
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

    std::string sprite = getSpriteForType(data.type);
    if (!sprite.empty()) {
        // Create Drawable with proper texture dimensions
        // layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height,
        // scale
        _registry.add_component(entity, ecs::component::Drawable{
                                            sprite, // texturePath
                                            0,      // layer
                                            88,     // width
                                            31,     // height
                                            31,     // rect_height (full sprite height)
                                            88,     // rect_width (full sprite width)
                                            0,      // left_corner_width
                                            0,      // left_corner_height
                                            1.0f    // scale
                                        });
        std::cout << "[GameClient] Created entity " << data.entityId << " at (" << data.x << ","
                  << data.y << ") with sprite: " << sprite << std::endl;
    } else {
        std::cout << "[GameClient] WARNING: No sprite for entity type "
                  << static_cast<int>(data.type) << std::endl;
    }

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
        default:
            return "";
    }
}
