#include "BombermanGameClient.hpp"
#include <chrono>

namespace bomberman {

BombermanGameClient::BombermanGameClient() {
    registerEcsComponents();

    _interpolation = std::make_shared<ecs::system::Interpolation>();
    _registry.get_system_manager().add_system(_interpolation);
}

BombermanGameClient::~BombermanGameClient() {
    if (isConnected()) {
        disconnect();
    }
}

void BombermanGameClient::registerEcsComponents() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Drawable>();
    _registry.register_component<ecs::component::TargetPosition>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::Owner>();
    _registry.register_component<ecs::component::Lifetime>();
    _registry.register_component<ecs::component::Destructible>();
    _registry.register_component<ecs::component::Scrolling>();
    _registry.register_component<ecs::component::BombermanEntityType>();
    _registry.register_component<ecs::component::Sound>();
}

bool BombermanGameClient::connect(const std::string &host, uint16_t port) {
    std::cout << "[BombermanClient] Connecting to " << host << ":" << port << std::endl;
    bool result = network::AsioClient::connect(host, port);
    std::cout << "[BombermanClient] Connect result: " << (result ? "success" : "failed")
              << std::endl;
    return result;
}

void BombermanGameClient::update(float deltaTime) {
    this->poll();

    _inputTimer += deltaTime;
    if (_inputTimer >= INPUT_SEND_INTERVAL) {
        sendInput();
        _inputTimer = 0.0f;
    }

    _pingTimer += deltaTime;
    if (_pingTimer >= PING_INTERVAL) {
        sendPing();
        _pingTimer = 0.0f;
    }

    updateExplosions(deltaTime);

    _interpolation->setDeltaTime(deltaTime);
    _registry.get_system_manager().run(_registry);
}

void BombermanGameClient::setInput(const BombermanInputState &input) {
    // Accumulate bomb press - don't overwrite if already true (prevents losing presses between
    // sends)
    bool bombWasRequested = _input.placeBomb;
    _input = input;
    if (bombWasRequested && !_input.placeBomb) {
        _input.placeBomb = true; // Keep the bomb request until it's sent
    }
}

void BombermanGameClient::sendInput() {
    if (!isConnected() || !_mapInitialized)
        return;

    int8_t dirX = static_cast<int8_t>(_input.right) - static_cast<int8_t>(_input.left);
    int8_t dirY = static_cast<int8_t>(_input.down) - static_cast<int8_t>(_input.up);

    bool inputChanged =
        (_input.left != _lastSentInput.left || _input.right != _lastSentInput.right ||
         _input.up != _lastSentInput.up || _input.down != _lastSentInput.down ||
         _input.placeBomb != _lastSentInput.placeBomb || _input.dash != _lastSentInput.dash);

    if (!inputChanged && dirX == 0 && dirY == 0 && !_input.placeBomb) {
        return;
    }

    network::bomberman::PlayerInput inputData;
    inputData.playerId = _myPlayerId;
    inputData.dirX = dirX;
    inputData.dirY = dirY;
    inputData.placeBomb = _input.placeBomb ? 1 : 0;
    inputData.dash = _input.dash ? 1 : 0;
    inputData.sequence = ++_inputSequence;

    auto packet = createPacket(network::bomberman::PacketType::BM_PLAYER_INPUT);
    packet << inputData;
    this->send(packet);

    _lastSentInput = _input;
    // Reset bomb after sending to prevent duplicate sends
    _input.placeBomb = false;
    _lastSentInput.placeBomb = false;
}

void BombermanGameClient::sendPing() {
    if (!isConnected())
        return;

    uint32_t timestamp =
        static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                  std::chrono::steady_clock::now().time_since_epoch())
                                  .count());

    network::bomberman::Ping pingData;
    pingData.timestamp = timestamp;

    auto packet = createPacket(network::bomberman::PacketType::BM_PING);
    packet << pingData;
    this->send(packet);
}

void BombermanGameClient::onUdpConnect() {
    std::cout << "[BombermanClient] Connected callback fired" << std::endl;
    network::AsioClient::onUdpConnect();
}

void BombermanGameClient::onUdpDisconnect() {
    std::cout << "[BombermanClient] Disconnected! (playerId was " << (int)_myPlayerId
              << ", mapInitialized was " << _mapInitialized << ")" << std::endl;

    // Clear all entity tracking maps to prevent memory leaks
    _playerToEntity.clear();
    _bombToEntity.clear();
    _bombToOwner.clear();
    _explosionEntities.clear();
    _wallEntities.clear();
    _powerupEntities.clear();
    _playerHudData.clear();

    _myPlayerId = 0;
    _mapInitialized = false;
    network::AsioClient::onUdpDisconnect();
    if (_onDisconnect) {
        _onDisconnect();
    }
}

void BombermanGameClient::onUdpError(const std::string &error) {
    std::cerr << "[BombermanClient] Network error: " << error << std::endl;
    network::AsioClient::onUdpError(error);
}

void BombermanGameClient::onUdpReceive(const network::Packet &packet) {
    network::AsioClient::onUdpReceive(packet);

    network::Packet pkt = packet;
    uint8_t rawType = static_cast<uint8_t>(pkt.getType());
    auto type = static_cast<network::bomberman::PacketType>(rawType);

    try {
        switch (type) {
            case network::bomberman::PacketType::BM_CONNECT_ACK:
                handleConnectAck(pkt);
                break;
            case network::bomberman::PacketType::BM_MAP_INIT:
                handleMapInit(pkt);
                break;
            case network::bomberman::PacketType::BM_GAME_START:
                handleGameStart(pkt);
                break;
            case network::bomberman::PacketType::BM_PLAYER_STATE:
                handlePlayerState(pkt);
                break;
            case network::bomberman::PacketType::BM_BOMB_SPAWN:
                handleBombSpawn(pkt);
                break;
            case network::bomberman::PacketType::BM_BOMB_EXPLODE:
                handleBombExplode(pkt);
                break;
            case network::bomberman::PacketType::BM_PLAYER_HIT:
                handlePlayerHit(pkt);
                break;
            case network::bomberman::PacketType::BM_PLAYER_ELIMINATED:
                handlePlayerEliminated(pkt);
                break;
            case network::bomberman::PacketType::BM_WALL_DESTROYED:
                handleWallDestroyed(pkt);
                break;
            case network::bomberman::PacketType::BM_POWERUP_SPAWN:
                handlePowerupSpawn(pkt);
                break;
            case network::bomberman::PacketType::BM_POWERUP_COLLECTED:
                handlePowerupCollected(pkt);
                break;
            case network::bomberman::PacketType::BM_GAME_STATE:
                handleGameState(pkt);
                break;
            case network::bomberman::PacketType::BM_GAME_END:
                handleGameEnd(pkt);
                break;
            case network::bomberman::PacketType::BM_PONG:
                handlePong(pkt);
                break;
            default:
                // Ignore base protocol packets (type < 100), they're handled by AsioClient
                if (rawType >= 100) {
                    std::cout << "[BombermanClient] Unknown packet type: " << (int)rawType
                              << std::endl;
                }
                break;
        }
    } catch (const std::exception &e) {
        std::cerr << "[BombermanClient] Error processing packet type " << (int)rawType << ": "
                  << e.what() << std::endl;
    }
}

void BombermanGameClient::handleConnectAck(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::ConnectAck))
        return;

    network::bomberman::ConnectAck ack;
    packet >> ack;

    if (ack.success) {
        _myPlayerId = ack.playerId;
        std::cout << "[BombermanClient] Connected as player " << (int)_myPlayerId << std::endl;
    } else {
        std::cerr << "[BombermanClient] Connection rejected" << std::endl;
    }
}

void BombermanGameClient::handleMapInit(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::MapInit))
        return;

    packet >> _map;
    _mapInitialized = true;

    std::cout << "[BombermanClient] Map initialized (" << (int)_map.width << "x" << (int)_map.height
              << ")" << std::endl;

    createMapEntities();

    if (_onMapInit) {
        _onMapInit(_map.width, _map.height, _map);
    }
}

void BombermanGameClient::handleGameStart(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::GameStart))
        return;
    network::bomberman::GameStart gameStart;
    packet >> gameStart;

    std::cout << "[BombermanClient] Game started! " << (int)gameStart.playerCount << " players, "
              << gameStart.gameDurationSeconds << "s duration" << std::endl;
}

void BombermanGameClient::handlePlayerState(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::PlayerState))
        return;
    network::bomberman::PlayerState state;
    packet >> state;

    size_t entityId = findPlayerEntity(state.playerId);
    if (entityId == SIZE_MAX) {
        entityId = createPlayerEntity(state.playerId, state.gridX, state.gridY);
    }

    auto &healths = _registry.get_components<ecs::component::Health>();
    auto &destructibles = _registry.get_components<ecs::component::Destructible>();
    auto &targetPositions = _registry.get_components<ecs::component::TargetPosition>();

    if (entityId < healths.size() && healths[entityId].has_value()) {
        healths[entityId]->current = state.lives;
    }

    _playerHudData[state.playerId].maxBombs = state.maxBombs;
    _playerHudData[state.playerId].activeBombs = state.activeBombs;

    if (entityId < destructibles.size() && destructibles[entityId].has_value()) {
        destructibles[entityId]->isAlive = state.isAlive != 0;
    }

    float targetX = getGridOffsetX() + state.gridX * CELL_SIZE;
    float targetY = getGridOffsetY() + state.gridY * CELL_SIZE;

    if (entityId < targetPositions.size() && targetPositions[entityId].has_value()) {
        targetPositions[entityId]->x = targetX;
        targetPositions[entityId]->y = targetY;
    }

    if (_onPlayerState) {
        _onPlayerState(state);
    }
}

void BombermanGameClient::handleBombSpawn(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::BombSpawn))
        return;
    network::bomberman::BombSpawn spawn;
    packet >> spawn;

    createBombEntity(spawn.bombId, spawn.ownerId, spawn.gridX, spawn.gridY);
    _bombToOwner[spawn.bombId] = spawn.ownerId;

    std::cout << "[BombermanClient] Bomb spawned at (" << (int)spawn.gridX << ", "
              << (int)spawn.gridY << ")" << std::endl;

    if (_onBombSpawn) {
        _onBombSpawn(spawn);
    }
}

void BombermanGameClient::handleBombExplode(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::BombExplode))
        return;
    network::bomberman::BombExplode explode;
    packet >> explode;

    uint8_t ownerId = 255;
    auto ownerIt = _bombToOwner.find(explode.bombId);
    if (ownerIt != _bombToOwner.end()) {
        ownerId = ownerIt->second;
        _bombToOwner.erase(ownerIt);
    }

    size_t bombEntityId = findBombEntity(explode.bombId);
    if (bombEntityId != SIZE_MAX) {
        destroyEntity(bombEntityId);
        _bombToEntity.erase(explode.bombId);
    }

    createExplosionEntity(explode.gridX, explode.gridY, explode.rangeUp, explode.rangeDown,
                          explode.rangeLeft, explode.rangeRight);

    std::cout << "[BombermanClient] Bomb exploded at (" << (int)explode.gridX << ", "
              << (int)explode.gridY << ") range: U" << (int)explode.rangeUp << " D"
              << (int)explode.rangeDown << " L" << (int)explode.rangeLeft << " R"
              << (int)explode.rangeRight << std::endl;

    if (_onBombExplode) {
        _onBombExplode(explode, ownerId);
    }
}

void BombermanGameClient::handlePlayerHit(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::PlayerHit))
        return;
    network::bomberman::PlayerHit hit;
    packet >> hit;

    size_t entityId = findPlayerEntity(hit.playerId);
    if (entityId != SIZE_MAX) {
        auto &healths = _registry.get_components<ecs::component::Health>();
        if (entityId < healths.size() && healths[entityId].has_value()) {
            healths[entityId]->current = hit.remainingLives;
        }
    }

    std::cout << "[BombermanClient] Player " << (int)hit.playerId
              << " hit! Lives: " << (int)hit.remainingLives << std::endl;

    if (_onPlayerHit) {
        _onPlayerHit(hit.playerId, hit.remainingLives);
    }
}

void BombermanGameClient::handlePlayerEliminated(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::PlayerEliminated))
        return;
    network::bomberman::PlayerEliminated eliminated;
    packet >> eliminated;

    size_t entityId = findPlayerEntity(eliminated.playerId);
    if (entityId != SIZE_MAX) {
        auto &destructibles = _registry.get_components<ecs::component::Destructible>();
        if (entityId < destructibles.size() && destructibles[entityId].has_value()) {
            destructibles[entityId]->isAlive = false;
        }
    }

    std::cout << "[BombermanClient] Player " << (int)eliminated.playerId << " eliminated!"
              << std::endl;

    if (_onPlayerEliminated) {
        _onPlayerEliminated(eliminated.playerId);
    }
}

void BombermanGameClient::handleWallDestroyed(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::WallDestroyed))
        return;
    network::bomberman::WallDestroyed destroyed;
    packet >> destroyed;

    if (_mapInitialized) {
        size_t index = destroyed.gridY * _map.width + destroyed.gridX;
        if (destroyed.gridX < _map.width && destroyed.gridY < _map.height) {
            _map.cells[index].type = static_cast<uint8_t>(network::bomberman::CellType::EMPTY);
        }
    }

    size_t wallEntityId = findWallEntity(destroyed.gridX, destroyed.gridY);
    if (wallEntityId != SIZE_MAX) {
        destroyEntity(wallEntityId);
        _wallEntities.erase({destroyed.gridX, destroyed.gridY});
    }

    std::cout << "[BombermanClient] Wall destroyed at (" << (int)destroyed.gridX << ", "
              << (int)destroyed.gridY << ") powerup: " << (destroyed.hasPowerup ? "yes" : "no")
              << std::endl;

    if (_onWallDestroyed) {
        _onWallDestroyed(destroyed.gridX, destroyed.gridY, destroyed.hasPowerup != 0);
    }
}

void BombermanGameClient::handlePowerupSpawn(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::PowerupSpawn))
        return;
    network::bomberman::PowerupSpawn spawn;
    packet >> spawn;

    if (_mapInitialized) {
        size_t index = spawn.gridY * _map.width + spawn.gridX;
        if (spawn.gridX < _map.width && spawn.gridY < _map.height) {
            _map.cells[index].type = static_cast<uint8_t>(network::bomberman::CellType::POWERUP);
        }
    }

    createPowerupEntity(spawn.gridX, spawn.gridY, spawn.powerupType);

    const char *typeNames[] = {"BOMB", "RANGE", "DASH"};
    std::cout << "[BombermanClient] Powerup spawned at (" << (int)spawn.gridX << ", "
              << (int)spawn.gridY << ") type: " << typeNames[spawn.powerupType % 3] << std::endl;

    if (_onPowerupSpawn) {
        _onPowerupSpawn(spawn.gridX, spawn.gridY);
    }
}

void BombermanGameClient::handlePowerupCollected(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::PowerupCollected))
        return;
    network::bomberman::PowerupCollected collected;
    packet >> collected;

    if (_mapInitialized) {
        size_t index = collected.gridY * _map.width + collected.gridX;
        if (collected.gridX < _map.width && collected.gridY < _map.height) {
            _map.cells[index].type = static_cast<uint8_t>(network::bomberman::CellType::EMPTY);
        }
    }

    size_t powerupEntityId = findPowerupEntity(collected.gridX, collected.gridY);
    if (powerupEntityId != SIZE_MAX) {
        destroyEntity(powerupEntityId);
        _powerupEntities.erase({collected.gridX, collected.gridY});
    }

    auto &hudData = _playerHudData[collected.playerId];
    hudData.maxBombs = collected.newMaxBombs;
    hudData.bombRange = collected.newBombRange;
    hudData.dashRange = collected.newDashRange;

    switch (static_cast<network::bomberman::PowerupType>(collected.powerupType)) {
        case network::bomberman::PowerupType::EXTRA_BOMB:
            hudData.bombPowerupsCollected++;
            break;
        case network::bomberman::PowerupType::EXTRA_RANGE:
            hudData.rangePowerupsCollected++;
            break;
        case network::bomberman::PowerupType::DASH:
            hudData.dashPowerupsCollected++;
            break;
    }

    if (_onPowerupCollected) {
        _onPowerupCollected(collected.playerId, collected.newMaxBombs);
    }
}

void BombermanGameClient::handleGameState(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::GameState))
        return;
    network::bomberman::GameState gameState;
    packet >> gameState;

    _remainingTime = gameState.remainingTimeSeconds;

    for (uint8_t i = 0; i < gameState.playerCount; ++i) {
        const auto &state = gameState.players[i];

        size_t entityId = findPlayerEntity(state.playerId);
        if (entityId == SIZE_MAX) {
            entityId = createPlayerEntity(state.playerId, state.gridX, state.gridY);
        }

        auto &healths = _registry.get_components<ecs::component::Health>();
        auto &destructibles = _registry.get_components<ecs::component::Destructible>();
        auto &targetPositions = _registry.get_components<ecs::component::TargetPosition>();

        if (entityId < healths.size() && healths[entityId].has_value()) {
            healths[entityId]->current = state.lives;
        }

        auto &hudData = _playerHudData[state.playerId];
        hudData.maxBombs = state.maxBombs;
        hudData.activeBombs = state.activeBombs;
        hudData.lives = state.lives;
        hudData.isAlive = state.isAlive != 0;
        hudData.bombRange = state.bombRange;
        hudData.dashRange = state.dashRange;

        if (entityId < destructibles.size() && destructibles[entityId].has_value()) {
            destructibles[entityId]->isAlive = state.isAlive != 0;
        }

        float targetX = getGridOffsetX() + state.gridX * CELL_SIZE;
        float targetY = getGridOffsetY() + state.gridY * CELL_SIZE;

        if (entityId < targetPositions.size() && targetPositions[entityId].has_value()) {
            targetPositions[entityId]->x = targetX;
            targetPositions[entityId]->y = targetY;
        }
    }

    if (_onGameState) {
        _onGameState(_remainingTime);
    }
}

void BombermanGameClient::handleGameEnd(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::GameEnd))
        return;
    network::bomberman::GameEnd end;
    packet >> end;

    std::cout << "[BombermanClient] Game ended! Winner: Player " << (int)end.winnerId
              << " (timeout: " << (end.isTimeout ? "yes" : "no")
              << ", draw: " << (end.isDraw ? "yes" : "no") << ")" << std::endl;

    if (_onGameEnd) {
        _onGameEnd(end.winnerId, end.isTimeout != 0, end.isDraw != 0);
    }
}

void BombermanGameClient::handlePong(network::Packet &packet) {
    if (packet.bytesRemaining() < sizeof(network::bomberman::Pong))
        return;
    network::bomberman::Pong pong;
    packet >> pong;
}

network::Packet BombermanGameClient::createPacket(network::bomberman::PacketType type) {
    return network::Packet(static_cast<network::PacketType>(static_cast<uint8_t>(type)));
}

size_t BombermanGameClient::findPlayerEntity(uint8_t playerId) const {
    auto it = _playerToEntity.find(playerId);
    if (it != _playerToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

size_t BombermanGameClient::findBombEntity(uint16_t bombId) const {
    auto it = _bombToEntity.find(bombId);
    if (it != _bombToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

size_t BombermanGameClient::createPlayerEntity(uint8_t playerId, uint8_t gridX, uint8_t gridY) {
    size_t entityId = _registry.spawn_entity();

    float pixelX = getGridOffsetX() + gridX * CELL_SIZE;
    float pixelY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(entityId, ecs::component::Position{pixelX, pixelY});
    _registry.add_component(entityId, ecs::component::Velocity{0.0f, 0.0f});
    _registry.add_component(entityId, ecs::component::TargetPosition{pixelX, pixelY});
    _registry.add_component(entityId, ecs::component::NetworkId{playerId});
    _registry.add_component(entityId, ecs::component::Health{3, 3});
    _registry.add_component(entityId, ecs::component::Destructible{true});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::PLAYER});

    _playerHudData[playerId] = PlayerHudData{1, 0};

    switch (playerId % 4) {
        case 0:
            _registry.add_component(entityId, _drawableGenerator.Generate_Player1(CELL_SIZE));
            break;
        case 1:
            _registry.add_component(entityId, _drawableGenerator.Generate_Player2(CELL_SIZE));
            break;
        case 2:
            _registry.add_component(entityId, _drawableGenerator.Generate_Player3(CELL_SIZE));
            break;
        case 3:
            _registry.add_component(entityId, _drawableGenerator.Generate_Player4(CELL_SIZE));
            break;
    }

    _playerToEntity[playerId] = entityId;

    std::cout << "[BombermanClient] Created player entity " << entityId << " for player "
              << (int)playerId << std::endl;

    return entityId;
}

size_t BombermanGameClient::createBombEntity(uint16_t bombId, uint8_t ownerId, uint8_t gridX,
                                             uint8_t gridY) {
    size_t entityId = _registry.spawn_entity();

    float pixelX = getGridOffsetX() + gridX * CELL_SIZE;
    float pixelY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(entityId, ecs::component::Position{pixelX, pixelY});
    _registry.add_component(entityId, ecs::component::NetworkId{bombId});
    _registry.add_component(entityId, ecs::component::Owner{ownerId});
    _registry.add_component(entityId, ecs::component::Lifetime{3.0f, 0.0f});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::BOMB});
    _registry.add_component(entityId, _drawableGenerator.Generate_Bomb(CELL_SIZE));

    _bombToEntity[bombId] = entityId;

    return entityId;
}

size_t BombermanGameClient::createExplosionEntity(uint8_t gridX, uint8_t gridY, uint8_t rangeUp,
                                                  uint8_t rangeDown, uint8_t rangeLeft,
                                                  uint8_t rangeRight) {
    size_t centerId = _registry.spawn_entity();
    float centerX = getGridOffsetX() + gridX * CELL_SIZE;
    float centerY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(centerId, ecs::component::Position{centerX, centerY});
    _registry.add_component(centerId, ecs::component::Lifetime{0.5f, 0.0f});
    _registry.add_component(
        centerId, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
    _registry.add_component(centerId, _drawableGenerator.Generate_ExplosionCenter(CELL_SIZE));
    _registry.add_component(centerId,
                            ecs::component::Sound{false, ecs::component::Sound_type::BOMB});
    _explosionEntities.push_back(centerId);

    for (uint8_t i = 1; i <= rangeUp; ++i) {
        size_t id = _registry.spawn_entity();
        float px = getGridOffsetX() + gridX * CELL_SIZE;
        float py = getGridOffsetY() + (gridY - i) * CELL_SIZE;
        _registry.add_component(id, ecs::component::Position{px, py});
        _registry.add_component(id, ecs::component::Lifetime{0.5f, 0.0f});
        _registry.add_component(
            id, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
        _registry.add_component(id, _drawableGenerator.Generate_ExplosionVertical(CELL_SIZE));
        _registry.add_component(id, ecs::component::Sound{false, ecs::component::Sound_type::BOMB});
        _explosionEntities.push_back(id);
    }

    for (uint8_t i = 1; i <= rangeDown; ++i) {
        size_t id = _registry.spawn_entity();
        float px = getGridOffsetX() + gridX * CELL_SIZE;
        float py = getGridOffsetY() + (gridY + i) * CELL_SIZE;
        _registry.add_component(id, ecs::component::Position{px, py});
        _registry.add_component(id, ecs::component::Lifetime{0.5f, 0.0f});
        _registry.add_component(
            id, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
        _registry.add_component(id, _drawableGenerator.Generate_ExplosionVertical(CELL_SIZE));
        _registry.add_component(id, ecs::component::Sound{false, ecs::component::Sound_type::BOMB});
        _explosionEntities.push_back(id);
    }

    for (uint8_t i = 1; i <= rangeLeft; ++i) {
        size_t id = _registry.spawn_entity();
        float px = getGridOffsetX() + (gridX - i) * CELL_SIZE;
        float py = getGridOffsetY() + gridY * CELL_SIZE;
        _registry.add_component(id, ecs::component::Position{px, py});
        _registry.add_component(id, ecs::component::Lifetime{0.5f, 0.0f});
        _registry.add_component(
            id, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
        _registry.add_component(id, _drawableGenerator.Generate_ExplosionHorizontal(CELL_SIZE));
        _registry.add_component(id, ecs::component::Sound{false, ecs::component::Sound_type::BOMB});
        _explosionEntities.push_back(id);
    }

    for (uint8_t i = 1; i <= rangeRight; ++i) {
        size_t id = _registry.spawn_entity();
        float px = getGridOffsetX() + (gridX + i) * CELL_SIZE;
        float py = getGridOffsetY() + gridY * CELL_SIZE;
        _registry.add_component(id, ecs::component::Position{px, py});
        _registry.add_component(id, ecs::component::Lifetime{0.5f, 0.0f});
        _registry.add_component(
            id, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
        _registry.add_component(id, _drawableGenerator.Generate_ExplosionHorizontal(CELL_SIZE));
        _registry.add_component(id, ecs::component::Sound{false, ecs::component::Sound_type::BOMB});
        _explosionEntities.push_back(id);
    }

    return centerId;
}

void BombermanGameClient::updateExplosions(float deltaTime) {
    auto &lifetimes = _registry.get_components<ecs::component::Lifetime>();

    for (auto it = _explosionEntities.begin(); it != _explosionEntities.end();) {
        size_t entityId = *it;
        if (entityId < lifetimes.size() && lifetimes[entityId].has_value()) {
            lifetimes[entityId]->elapsed += deltaTime;
            if (lifetimes[entityId]->elapsed >= lifetimes[entityId]->duration) {
                destroyEntity(entityId);
                it = _explosionEntities.erase(it);
                continue;
            }
        }
        ++it;
    }
}

void BombermanGameClient::destroyEntity(size_t entityId) { _registry.kill_entity(entityId); }

float BombermanGameClient::getGridOffsetX() const {
    if (!_mapInitialized)
        return 0.0f;
    float mapWidth = _map.width * CELL_SIZE;
    return (SCREEN_WIDTH - mapWidth) / 2.0f;
}

float BombermanGameClient::getGridOffsetY() const {
    if (!_mapInitialized)
        return HUD_HEIGHT;
    float mapHeight = _map.height * CELL_SIZE;
    return HUD_HEIGHT + (SCREEN_HEIGHT - HUD_HEIGHT - mapHeight) / 2.0f;
}

void BombermanGameClient::createMapEntities() {
    for (auto &[pos, entityId] : _wallEntities) {
        destroyEntity(entityId);
    }
    _wallEntities.clear();

    for (auto &[pos, entityId] : _powerupEntities) {
        destroyEntity(entityId);
    }
    _powerupEntities.clear();

    for (size_t entityId : _explosionEntities) {
        destroyEntity(entityId);
    }
    _explosionEntities.clear();

    size_t floorCount = 0;

    for (uint8_t y = 0; y < _map.height; ++y) {
        for (uint8_t x = 0; x < _map.width; ++x) {
            createFloorEntity(x, y);
            floorCount++;

            size_t index = y * _map.width + x;
            auto cellType = static_cast<network::bomberman::CellType>(_map.cells[index].type);

            switch (cellType) {
                case network::bomberman::CellType::WALL_INDESTRUCTIBLE:
                    createWallEntity(x, y, false);
                    break;
                case network::bomberman::CellType::WALL_DESTRUCTIBLE:
                    createWallEntity(x, y, true);
                    break;
                case network::bomberman::CellType::POWERUP:
                    createPowerupEntity(x, y);
                    break;
                default:
                    break;
            }
        }
    }

    std::cout << "[BombermanClient] Created " << floorCount << " floor, " << _wallEntities.size()
              << " wall, " << _powerupEntities.size() << " powerup entities" << std::endl;
}

size_t BombermanGameClient::createWallEntity(uint8_t gridX, uint8_t gridY, bool isDestructible) {
    size_t entityId = _registry.spawn_entity();

    float pixelX = getGridOffsetX() + gridX * CELL_SIZE;
    float pixelY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(entityId, ecs::component::Position{pixelX, pixelY});
    _registry.add_component(entityId, ecs::component::Destructible{isDestructible});

    auto wallType = isDestructible ? network::bomberman::EntityType::WALL_DESTRUCTIBLE
                                   : network::bomberman::EntityType::WALL_INDESTRUCTIBLE;
    _registry.add_component(entityId, ecs::component::BombermanEntityType{wallType});

    if (isDestructible) {
        _registry.add_component(entityId, _drawableGenerator.Generate_WallDestructible(CELL_SIZE));
    } else {
        _registry.add_component(entityId,
                                _drawableGenerator.Generate_WallIndestructible(CELL_SIZE));
    }

    _wallEntities[{gridX, gridY}] = entityId;

    return entityId;
}

size_t BombermanGameClient::createPowerupEntity(uint8_t gridX, uint8_t gridY, uint8_t powerupType) {
    size_t entityId = _registry.spawn_entity();

    float pixelX = getGridOffsetX() + gridX * CELL_SIZE;
    float pixelY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(entityId, ecs::component::Position{pixelX, pixelY});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::POWERUP});

    switch (static_cast<network::bomberman::PowerupType>(powerupType)) {
        case network::bomberman::PowerupType::EXTRA_BOMB:
            _registry.add_component(entityId, _drawableGenerator.Generate_PowerupBomb(CELL_SIZE));
            break;
        case network::bomberman::PowerupType::EXTRA_RANGE:
            _registry.add_component(entityId, _drawableGenerator.Generate_PowerupFlame(CELL_SIZE));
            break;
        case network::bomberman::PowerupType::DASH:
            _registry.add_component(entityId, _drawableGenerator.Generate_PowerupSpeed(CELL_SIZE));
            break;
        default:
            _registry.add_component(entityId, _drawableGenerator.Generate_PowerupBomb(CELL_SIZE));
            break;
    }

    _powerupEntities[{gridX, gridY}] = entityId;

    return entityId;
}

size_t BombermanGameClient::createFloorEntity(uint8_t gridX, uint8_t gridY) {
    size_t entityId = _registry.spawn_entity();

    float pixelX = getGridOffsetX() + gridX * CELL_SIZE;
    float pixelY = getGridOffsetY() + gridY * CELL_SIZE;

    _registry.add_component(entityId, ecs::component::Position{pixelX, pixelY});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::FLOOR});
    _registry.add_component(entityId, _drawableGenerator.Generate_Floor(CELL_SIZE));

    return entityId;
}

size_t BombermanGameClient::findWallEntity(uint8_t gridX, uint8_t gridY) const {
    auto it = _wallEntities.find({gridX, gridY});
    if (it != _wallEntities.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

size_t BombermanGameClient::findPowerupEntity(uint8_t gridX, uint8_t gridY) const {
    auto it = _powerupEntities.find({gridX, gridY});
    if (it != _powerupEntities.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

} // namespace bomberman