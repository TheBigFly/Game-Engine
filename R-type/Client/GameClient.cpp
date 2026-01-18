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
                                                      _input.attachPod, ++_inputSequence);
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
        case network::PacketType::LEVEL_TRANSITION:
            handleLevelTransition(pkt);
            break;
        case network::PacketType::READY_STATUS:
            handleReadyStatus(pkt);
            break;
        case network::PacketType::GAME_START:
            handleGameStart(pkt);
            break;
        case network::PacketType::RESPAWN_COUNTDOWN:
            handleRespawnCountdown(pkt);
            break;
        case network::PacketType::ENDLESS_INFO:
            handleEndlessInfo(pkt);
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
        _networkToType.erase(data.entityId);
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
        int32_t oldHealth = healths[entity]->current;
        healths[entity]->current = data.currentHealth;
        healths[entity]->max = data.maxHealth;

        // Check if this is the final boss and switch to low HP sprite
        auto typeIt = _networkToType.find(data.entityId);
        if (typeIt != _networkToType.end() &&
            typeIt->second == network::payload::EntityType::ENEMY_BOSS_FINAL) {
            float healthPercent =
                static_cast<float>(data.currentHealth) / static_cast<float>(data.maxHealth);
            float oldHealthPercent =
                static_cast<float>(oldHealth) / static_cast<float>(data.maxHealth);

            // Switch to low HP sprite when health drops below 30%
            if (healthPercent <= 0.30f && oldHealthPercent > 0.30f) {
                auto &drawables = _registry.get_components<ecs::component::Drawable>();
                if (entity < drawables.size() && drawables[entity].has_value()) {
                    drawables[entity] = _generator.Generate_FinalBossEnnemyLowHP();
                    std::cout << "[GameClient] Boss switched to low HP sprite!" << std::endl;
                }
            }
        }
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
    std::cout << "[Client] Scores - P1: " << data.player1Score << ", P2: " << data.player2Score
              << ", P3: " << data.player3Score << ", P4: " << data.player4Score << std::endl;
    if (data.isEndlessMode) {
        std::cout << "[Client] Endless Mode - Wave: " << data.waveReached
                  << ", Survival Time: " << data.survivalTime << "s" << std::endl;
    }

    if (_onGameEnd) {
        _onGameEnd(data.victory, data.finalScore, data.playerCount, data.player1Score,
                   data.player2Score, data.player3Score, data.player4Score, data.isEndlessMode,
                   data.waveReached, data.survivalTime);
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

void GameClient::handleLevelTransition(network::Packet packet) {
    network::payload::LevelTransition data;
    packet >> data;

    std::cout << "[Client] Level " << (int)data.completedLevel
              << " complete! Next level: " << (int)data.nextLevel << std::endl;
    std::cout << "[Client] Scores - P1: " << data.player1Score << ", P2: " << data.player2Score
              << ", P3: " << data.player3Score << ", P4: " << data.player4Score << std::endl;

    if (_onLevelTransition) {
        _onLevelTransition(data.completedLevel, data.nextLevel, data.player1Score,
                           data.player2Score, data.player3Score, data.player4Score);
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
                               data.type != network::payload::EntityType::PLAYER_LASER &&
                               data.type != network::payload::EntityType::ENEMY_LASER &&
                               data.type != network::payload::EntityType::ENEMY_MISSILE &&
                               data.type != network::payload::EntityType::ENEMY_MISSILE_HEAVY);
    if (needsInterpolation) {
        _registry.add_component(entity, ecs::component::TargetPosition{data.x, data.y});
    }

    std::string sprite = getSpriteForType(data.type);
    switch (data.type) {
        case network::payload::EntityType::PLAYER: {
            // Use playerIndex from server to select correct sprite
            switch (data.playerIndex % 4) {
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
            _registry.add_component(entity, _generator.Generate_Missile1());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::Sound_type::SHOOT});
            break;
        case network::payload::EntityType::PLAYER_LASER:
            _registry.add_component(entity, _generator.Generate_Missile2());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::Sound_type::SHOOT});
            break;
        case network::payload::EntityType::ENEMY_LASER:
            _registry.add_component(entity, _generator.Generate_Lazer());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::Sound_type::SHOOT});
            break;
        case network::payload::EntityType::ENEMY_MISSILE:
            _registry.add_component(entity, _generator.Generate_Lazer());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::Sound_type::SHOOT});
            break;
        case network::payload::EntityType::ENEMY_MISSILE_HEAVY:
            _registry.add_component(entity, _generator.Generate_EnemyMissileHeavy());
            _registry.add_component(
                entity, ecs::component::Sound{false, ecs::component::Sound_type::SHOOT});
            break;
        case network::payload::EntityType::ENEMY_BASIC:
            _registry.add_component(entity, _generator.Generate_BasicEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_BOSS:
            _registry.add_component(entity, _generator.Generate_BossEnnemy());
            _registry.add_component(entity, ecs::component::Sound{});
            break;
        case network::payload::EntityType::ENEMY_BOSS_FINAL:
            _registry.add_component(entity, _generator.Generate_FinalBossEnnemy());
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
            _registry.add_component(entity, _generator.Generate_Pod_ally());
            break;
        case network::payload::EntityType::POWERUP_SHIELD:
            // Use health powerup sprite as placeholder until shield sprite is added
            _registry.add_component(entity, _generator.Generate_PowerUpHealth());
            break;
        case network::payload::EntityType::POWERUP_SPEED:
            // Use health powerup sprite as placeholder until speed sprite is added
            _registry.add_component(entity, _generator.Generate_PowerUpHealth());
            break;
        case network::payload::EntityType::POD:
            _registry.add_component(entity, _generator.Generate_Pod_ally());
            break;
        default:
            break;
    }
    std::cout << "[GameClient] Created entity " << data.entityId << " at (" << data.x << ","
              << data.y << ") with sprite: " << sprite << std::endl;

    _networkToEntity[data.entityId] = entity;
    _networkToType[data.entityId] = data.type;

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
        case network::payload::EntityType::ENEMY_BOSS_FINAL:
            return "mothership.png";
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
        case network::payload::EntityType::POWERUP_SHIELD:
            return "powerup_health.png"; // Placeholder
        case network::payload::EntityType::POWERUP_SPEED:
            return "powerup_health.png"; // Placeholder
        case network::payload::EntityType::POD:
            return "pod.png";
        case network::payload::EntityType::PLAYER_LASER:
            return "laser.png";
        case network::payload::EntityType::ENEMY_LASER:
            return "laser.png";
        case network::payload::EntityType::ENEMY_MISSILE:
            return "missile.png";
        default:
            return "";
    }
}

bool GameClient::isSequenceNewer(uint32_t incoming, uint32_t last) {
    const uint32_t HALF_RANGE = 2147483648;
    return (incoming != last) && ((incoming - last) < HALF_RANGE);
}

void GameClient::handleReadyStatus(network::Packet packet) {
    network::payload::ReadyStatus data;
    packet >> data;

    std::cout << "[Client] Ready status: " << (int)data.readyCount << "/" << (int)data.playerCount
              << " players ready" << std::endl;

    if (_onReadyStatus) {
        _onReadyStatus(data.playerCount, data.readyCount, data.player1Ready, data.player2Ready,
                       data.player3Ready, data.player4Ready);
    }
}

void GameClient::sendReady(bool ready) {
    auto packet = network::PacketBuilder::playerReady(ready);
    packet.setSequence(++_inputSequence);
    this->send(packet);
    std::cout << "[Client] Sent ready status: " << (ready ? "ready" : "not ready") << std::endl;
}

void GameClient::sendLeave() {
    network::Packet packet(network::PacketType::PLAYER_LEAVE);
    packet.setSequence(++_inputSequence);
    this->send(packet);
    std::cout << "[Client] Sent leave request" << std::endl;
}

void GameClient::handleGameStart(network::Packet packet) {
    network::payload::GameStart data;
    packet >> data;

    std::cout << "[Client] Game started! Level: " << (int)data.levelId << std::endl;

    if (_onGameStart) {
        _onGameStart(data.levelId);
    }
}

void GameClient::handleRespawnCountdown(network::Packet packet) {
    network::payload::RespawnCountdown data;
    packet >> data;

    if (_onRespawnCountdown) {
        _onRespawnCountdown(data.timeRemaining, data.totalTime);
    }
}

void GameClient::handleEndlessInfo(network::Packet packet) {
    network::payload::EndlessInfo data;
    packet >> data;

    if (_onEndlessInfo) {
        _onEndlessInfo(data.waveNumber, data.survivalTime, data.difficultyMultiplier,
                       data.bossActive);
    }
}
