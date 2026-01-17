#include "RTypeServer.hpp"
#include "Ecs/Systems/Sys_Movement.hpp"

namespace rtype {

RTypeServer::RTypeServer() : _waveManager(0) {
    registerComponents();
    initializeSystems();
    setupContextCallbacks();
}

void RTypeServer::registerComponents() {
    _registry.register_component<ecs::component::Position>();
    _registry.register_component<ecs::component::Velocity>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Destructible>();
    _registry.register_component<ecs::component::Collision>();
    _registry.register_component<ecs::component::Lifetime>();
    _registry.register_component<ecs::component::EntityTypeComp>();
    _registry.register_component<ecs::component::Owner>();
    _registry.register_component<ecs::component::Damage>();
    _registry.register_component<ecs::component::Input>();
    _registry.register_component<ecs::component::FireCooldown>();
    _registry.register_component<ecs::component::PodState>();
}

void RTypeServer::initializeSystems() {
    _inputProcessing = std::make_shared<system::InputProcessing>();
    _shooting = std::make_shared<system::Shooting>();
    _movement = std::make_shared<ecs::system::Movement>();
    _enemyAI = std::make_shared<system::EnemyAI>();
    _collision = std::make_shared<system::ServerCollision>();
    _damageProcessing = std::make_shared<system::DamageProcessing>();
    _bounds = std::make_shared<system::Bounds>();
    _lifetime = std::make_shared<system::ServerLifetime>();
    _cleanupProcessing = std::make_shared<system::CleanupProcessing>();
    _waveSpawner = std::make_shared<system::WaveSpawner>();
    _gameRules = std::make_shared<system::GameRules>();
    _networkSync = std::make_shared<system::NetworkSync>();

    _inputProcessing->setContext(&_context);
    _inputProcessing->setPlayerSpeed(config::PLAYER_SPEED);
    _shooting->setContext(&_context);
    _enemyAI->setContext(&_context);
    _lifetime->setContext(&_context);
    _damageProcessing->setContext(&_context);
    _damageProcessing->setCollisionSystem(_collision.get());
    _cleanupProcessing->setContext(&_context);
    _cleanupProcessing->setBoundsSystem(_bounds.get());
    _cleanupProcessing->setLifetimeSystem(_lifetime.get());
    _waveSpawner->setContext(&_context);
    _waveSpawner->setWaveManager(&_waveManager);
    _gameRules->setContext(&_context);
    _networkSync->setContext(&_context);

    _enemyAI->setShootCallback([this](uint32_t enemyNetId, float x, float y) {
        spawnEntity(x, y, network::payload::EntityType::ENEMY_MISSILE, config::ENEMY_MISSILE_SPEED,
                    0, 1, 0);
    });

    _enemyAI->setShootHeavyCallback([this](uint32_t enemyNetId, float x, float y) {
        spawnEntity(x, y, network::payload::EntityType::ENEMY_MISSILE_HEAVY, -250.0f,
                    0, 1, 0);
    });

    _enemyAI->setPlayerShootCallback([this](uint32_t ownerNetId, float x, float y) {
        spawnEntity(x, y, network::payload::EntityType::PLAYER_MISSILE, config::MISSILE_SPEED, 0, 1,
                    ownerNetId);
    });

    _context.networkToEntity = &_networkToEntity;
    _context.entityTypes = &_entityTypes;

    auto &systemManager = _registry.get_system_manager();
    systemManager.add_system(_inputProcessing);
    systemManager.add_system(_shooting);
    systemManager.add_system(_waveSpawner);
    systemManager.add_system(_enemyAI);
    systemManager.add_system(_movement);
    systemManager.add_system(_collision);
    systemManager.add_system(_damageProcessing);
    systemManager.add_system(_bounds);
    systemManager.add_system(_lifetime);
    systemManager.add_system(_cleanupProcessing);
    systemManager.add_system(_gameRules);
    systemManager.add_system(_networkSync);
}

void RTypeServer::setupContextCallbacks() {
    _context.broadcastPosition = [this](uint32_t netId, float x, float y, float vx, float vy) {
        broadcastEntityPosition(netId, x, y, vx, vy);
    };
    _context.broadcastHealth = [this](uint32_t netId, int32_t current, int32_t max) {
        broadcastEntityHealth(netId, current, max);
    };
    _context.broadcastScore = [this](uint32_t playerNetId, uint32_t score) {
        broadcastScoreUpdate(playerNetId, score);
    };
    _context.broadcastGameEnd = [this](bool victory) { broadcastGameEnd(victory); };
    _context.broadcastWorldUpdate =
        [this](const std::vector<network::payload::WorldUpdateEntry> &entries) {
            broadcastWorldUpdate(entries);
        };
}

void RTypeServer::setExpectedPlayers(const std::vector<std::string> &playerNames) {
    _expectedPlayers = playerNames;
    std::cout << "[RTypeServer] Expecting " << playerNames.size() << " players" << std::endl;
}

void RTypeServer::setLevel(uint8_t levelId) { _levelId = levelId; }

void RTypeServer::setGameMode(uint8_t mode) {
    _gameMode = mode;
    std::cout << "[RTypeServer] Game mode set to " << (mode == 1 ? "ENDLESS" : "NORMAL") << std::endl;
}

void RTypeServer::setSeed(uint32_t seed) {
    _seed = seed;
    _waveManager = WaveManager(seed);
}

bool RTypeServer::start(uint16_t port) {
    if (!network::AsioServer::start(port))
        return false;

    _waveManager.setObstacleCallback([this](const ObstacleSpawn &obs) { spawnObstacle(obs); });

    if (isEndlessMode()) {
        _waveManager.setEndlessMode(true);
        _waveManager.loadEndlessLevel();
    } else {
        _waveManager.loadLevel(_levelId);
    }
    _context.gameState = GameState::WAITING_PLAYERS;
    std::cout << "[RTypeServer] Started on port " << port << std::endl;
    std::cout << "[RTypeServer] Level: " << (int)_levelId << ", Seed: " << _seed
              << ", Mode: " << (isEndlessMode() ? "ENDLESS" : "NORMAL") << std::endl;
    return true;
}

void RTypeServer::stop() {
    network::AsioServer::stop();
    std::cout << "[RTypeServer] Stopped" << std::endl;
}

bool RTypeServer::isRunning() const {
    return network::AsioServer::isRunning() && _context.gameState != GameState::ENDED;
}

void RTypeServer::update(float deltaTime) {
    this->poll();

    _context.deltaTime = deltaTime;
    _gameTime += deltaTime;
    _context.gameTime = _gameTime;
    updateContextState();

    switch (_context.gameState) {
        case GameState::WAITING_PLAYERS:
            if (_expectedPlayers.empty() && _connectedPlayers >= 1) {
                _context.gameState = GameState::RUNNING;
                broadcastGameStart();
                std::cout << "[RTypeServer] Game starting with " << (int)_connectedPlayers
                          << " players" << std::endl;
            } else if (!_expectedPlayers.empty() && _connectedPlayers >= _expectedPlayers.size()) {
                _context.gameState = GameState::RUNNING;
                broadcastGameStart();
                std::cout << "[RTypeServer] Game starting with all expected players" << std::endl;
            }
            break;

        case GameState::RUNNING:
            runSystems();
            processSystemResults();
            if (isEndlessMode()) {
                updateDeadPlayerRespawns(deltaTime);
            }
            break;

        case GameState::LEVEL_TRANSITION:
            if (areAllPlayersReady()) {
                resetPlayersReady();
                loadNextLevel();
            }
            break;

        case GameState::VICTORY:
        case GameState::DEFEAT:
            _endGameTimer += deltaTime;
            if (_endGameTimer > END_GAME_DELAY)
                _context.gameState = GameState::ENDED;
            break;

        case GameState::ENDED:
            break;
    }
}

void RTypeServer::updateContextState() {
    _context.alivePlayerCount = getAlivePlayerCount();
    _context.connectedPlayerCount = _connectedPlayers;
}

void RTypeServer::runSystems() {
    _context.clear();

    _movement->setDeltaTime(_context.deltaTime);

    _registry.get_system_manager().run(_registry);
}

void RTypeServer::processSystemResults() {
    processMissileRequests();
    processSpawnRequests();
    processHealthUpdates();
    processScoreUpdates();
    processPlayerDeaths();
    processPowerupSpawns();
    processDestroyRequests();
    processGameStateChanges();
}

void RTypeServer::processMissileRequests() {
    for (const auto &req : _shooting->getMissileRequests()) {
        spawnEntity(req.x, req.y, req.missileType, config::MISSILE_SPEED, 0, 1, req.ownerNetworkId);
    }
    _shooting->clearMissileRequests();
}

void RTypeServer::processSpawnRequests() {
    for (const auto &spawn : _context.entitiesToSpawn) {
        spawnEntity(spawn.x, spawn.y, spawn.type, spawn.vx, spawn.vy, spawn.health, spawn.ownerId);
    }
    _collision->clearCollisions();
}

void RTypeServer::processHealthUpdates() {
    auto &healths = _registry.get_components<ecs::component::Health>();
    for (const auto &update : _context.healthUpdates) {
        size_t entity = findEntityByNetworkId(update.networkId);
        if (entity != SIZE_MAX && entity < healths.size() && healths[entity].has_value()) {
            broadcastEntityHealth(update.networkId, healths[entity]->current, healths[entity]->max);
        }
    }
}

void RTypeServer::processScoreUpdates() {
    for (const auto &update : _context.scoreUpdates) {
        addScore(update.playerNetworkId, update.points);
    }
}

void RTypeServer::processPlayerDeaths() {
    for (uint32_t playerNetId : _context.playerDeaths) {
        killPlayer(playerNetId);
    }
}

void RTypeServer::processPowerupSpawns() {
    for (const auto &[x, y] : _context.podsToSpawn) {
        uint32_t podNetId =
            spawnEntity(x, y, network::payload::EntityType::POD, 0, 0, config::POD_MAX_HEALTH);
        size_t podEntity = findEntityByNetworkId(podNetId);
        if (podEntity != SIZE_MAX) {
            _registry.add_component<ecs::component::PodState>(podEntity,
                                                              ecs::component::PodState());
        }
    }
}

void RTypeServer::processDestroyRequests() {
    std::unordered_set<uint32_t> destroyed;
    for (const auto &req : _context.entitiesToDestroy) {
        if (destroyed.count(req.networkId) > 0)
            continue;
        destroyed.insert(req.networkId);
        destroyEntity(req.networkId);
    }
}

void RTypeServer::processGameStateChanges() { checkGameState(); }

void RTypeServer::checkGameState() {
    bool hasEnemies = false;
    bool hasBoss = false;
    for (const auto &[netId, type] : _entityTypes) {
        if (type == network::payload::EntityType::ENEMY_BASIC ||
            type == network::payload::EntityType::ENEMY_FAST ||
            type == network::payload::EntityType::ENEMY_TANK ||
            type == network::payload::EntityType::ENEMY_SHOOTER) {
            hasEnemies = true;
        }
        if (type == network::payload::EntityType::ENEMY_BOSS ||
            type == network::payload::EntityType::ENEMY_BOSS_FINAL) {
            hasBoss = true;
            hasEnemies = true;
        }
    }

    // Check if endless boss was defeated
    if (isEndlessMode() && _waveManager.isEndlessBossWave() && !hasBoss) {
        _waveManager.setEndlessBossDefeated();
    }

    if (_context.gameState == GameState::RUNNING && _players.empty()) {
        std::cout << "[RTypeServer] All players disconnected. Ending game." << std::endl;
        _context.gameState = GameState::ENDED;
        return;
    }

    if (!isEndlessMode()) {
        bool levelComplete = _waveManager.isLevelComplete();
        if ((levelComplete && !hasEnemies) || (_bossSpawned && !hasBoss)) {
            if (_levelId < MAX_LEVEL) {
                _context.gameState = GameState::LEVEL_TRANSITION;
                _levelTransitionTimer = 0.0f;
                resetPlayersReady();
                broadcastLevelTransition(_levelId, _levelId + 1);
                broadcastReadyStatus();
                std::cout << "[RTypeServer] Level " << (int)_levelId << " complete! Showing scores..."
                          << std::endl;
            } else {
                _context.gameState = GameState::VICTORY;
                broadcastGameEnd(true);
                std::cout << "[RTypeServer] VICTORY! All levels completed! Final score: "
                          << getTotalScore() << std::endl;
            }
            return;
        }
    }

    bool hasConnectedPlayers = false;
    bool allConnectedPlayersDead = true;
    for (const auto &[clientId, player] : _players) {
        hasConnectedPlayers = true;
        if (findEntityByNetworkId(player.networkId) != SIZE_MAX) {
            allConnectedPlayersDead = false;
            break;
        }
    }

    if (hasConnectedPlayers && allConnectedPlayersDead) {
        if (isEndlessMode() && !_deadPlayers.empty()) {
            return;
        }
        _context.gameState = GameState::DEFEAT;
        broadcastGameEnd(false);
        std::cout << "[RTypeServer] DEFEAT! Final score: " << getTotalScore() << std::endl;
    }
}

void RTypeServer::onClientConnect(network::ClientId clientId) {
    std::cout << "[RTypeServer] Client " << clientId << " connected" << std::endl;

    std::string playerName = "Player" + std::to_string(clientId);
    if (clientId > 0 && (clientId - 1) < _expectedPlayers.size()) {
        playerName = _expectedPlayers[clientId - 1];
    }

    spawnPlayer(clientId, playerName);
    _connectedPlayers++;
    sendGameStateToClient(clientId);
}

void RTypeServer::onClientDisconnect(network::ClientId clientId) {
    std::cout << "[RTypeServer] Client " << clientId << " disconnected" << std::endl;

    auto it = _players.find(clientId);
    if (it != _players.end()) {
        destroyEntity(it->second.networkId);
        _players.erase(it);
        _connectedPlayers--;
    }
}

void RTypeServer::onClientReceive(network::ClientId clientId, const network::Packet &packet) {
    network::Packet pkt = packet;

    switch (pkt.getType()) {
        case network::PacketType::PLAYER_INPUT:
            handlePlayerInput(clientId, pkt);
            break;
        case network::PacketType::PING:
            handlePing(clientId, pkt);
            break;
        case network::PacketType::PLAYER_READY: {
            network::payload::PlayerReady data;
            pkt >> data;
            handlePlayerReady(clientId, data.ready);
            break;
        }
        case network::PacketType::PLAYER_LEAVE:
            handlePlayerLeave(clientId);
            break;
        default:
            break;
    }

    auto it = _players.find(clientId);
    if (it != _players.end()) {
        it->second.lastActivity = std::chrono::steady_clock::now();
    }
}

void RTypeServer::onServerError(const std::string &error) {
    std::cerr << "[RTypeServer] Network error: " << error << std::endl;
}

void RTypeServer::handlePlayerInput(network::ClientId clientId, network::Packet &packet) {
    if (_context.gameState != GameState::RUNNING)
        return;

    network::payload::PlayerInput input;
    packet >> input;

    auto *player = getPlayerByClientId(clientId);
    if (!player)
        return;

    if (input.sequence <= player->lastInputSequence && player->lastInputSequence != 0) {
        return;
    }
    player->lastInputSequence = input.sequence;

    size_t entity = findEntityByNetworkId(player->networkId);
    if (entity == SIZE_MAX)
        return;

    auto &inputs = _registry.get_components<ecs::component::Input>();
    if (entity < inputs.size() && inputs[entity]) {
        inputs[entity]->moveX = input.moveX;
        inputs[entity]->moveY = input.moveY;
        inputs[entity]->shoot = input.shoot;
        inputs[entity]->attachPod = input.attachPod;
        inputs[entity]->sequence = input.sequence;
    }
}

void RTypeServer::handlePing(network::ClientId clientId, network::Packet &packet) {
    network::payload::Ping pingData;
    packet >> pingData;

    uint32_t serverTime =
        static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                  std::chrono::steady_clock::now().time_since_epoch())
                                  .count());

    auto pong = network::PacketBuilder::pong(pingData.timestamp, serverTime);
    this->send(clientId, pong);
}

uint32_t RTypeServer::spawnEntity(float x, float y, network::payload::EntityType type, float vx,
                                  float vy, int32_t health, uint32_t ownerId) {
    size_t entity = _registry.spawn_entity();
    uint32_t netId = _nextNetworkId++;

    _registry.add_component(entity, ecs::component::Position{x, y});
    _registry.add_component(entity, ecs::component::Velocity{vx, vy});
    _registry.add_component(entity, ecs::component::Health{health, health});
    _registry.add_component(entity, ecs::component::NetworkId{netId});
    _registry.add_component(entity, ecs::component::EntityTypeComp{type});

    const auto &configRegistry = EntityConfigRegistry::getInstance();
    const auto &entityConfig = configRegistry.getConfig(type);
    float width = entityConfig.width;
    float height = entityConfig.height;

    if (type == network::payload::EntityType::ENEMY_BOSS ||
        type == network::payload::EntityType::ENEMY_BOSS_FINAL) {
        _bossSpawned = true;
    }

    _registry.add_component(entity, ecs::component::Collision{width, height});

    if (ownerId != 0) {
        _registry.add_component(entity, ecs::component::Owner{ownerId});
    }

    const auto &missileConfig = configRegistry.getConfig(type);
    if (type == network::payload::EntityType::PLAYER_MISSILE ||
        type == network::payload::EntityType::PLAYER_LASER) {
        _registry.add_component(entity, ecs::component::Damage{missileConfig.damage});
        _registry.add_component(entity, ecs::component::Lifetime{config::MISSILE_LIFETIME});
    } else if (type == network::payload::EntityType::ENEMY_MISSILE) {
        _registry.add_component(entity, ecs::component::Damage{missileConfig.damage});
        _registry.add_component(entity, ecs::component::Lifetime{config::MISSILE_LIFETIME});
    }

    _networkToEntity[netId] = entity;
    _entityTypes[netId] = type;

    broadcastEntitySpawn(netId, type, x, y, vx, vy, health);
    return netId;
}

void RTypeServer::destroyEntity(uint32_t networkId) {
    size_t entity = findEntityByNetworkId(networkId);
    if (entity == SIZE_MAX)
        return;

    broadcastEntityDestroy(networkId);
    _registry.kill_entity(entity);
    _networkToEntity.erase(networkId);
    _entityTypes.erase(networkId);
}

void RTypeServer::spawnPlayer(network::ClientId clientId, const std::string &name) {
    float spawnY = config::PLAYER_SPAWN_Y_START + _connectedPlayers * config::PLAYER_SPAWN_Y_OFFSET;

    size_t entity = _registry.spawn_entity();
    uint32_t netId = _nextNetworkId++;

    _registry.add_component(entity, ecs::component::Position{config::PLAYER_SPAWN_X, spawnY});
    _registry.add_component(entity, ecs::component::Velocity{0, 0});
    _registry.add_component(
        entity, ecs::component::Health{config::PLAYER_MAX_HEALTH, config::PLAYER_MAX_HEALTH});
    _registry.add_component(entity, ecs::component::NetworkId{netId});
    _registry.add_component(entity,
                            ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    _registry.add_component(entity,
                            ecs::component::Collision{config::PLAYER_WIDTH, config::PLAYER_HEIGHT});
    _registry.add_component(entity, ecs::component::Input{});
    _registry.add_component(entity, ecs::component::FireCooldown{config::PLAYER_FIRE_COOLDOWN});

    _networkToEntity[netId] = entity;
    _entityTypes[netId] = network::payload::EntityType::PLAYER;

    uint8_t playerIndex = static_cast<uint8_t>(_connectedPlayers);

    PlayerData player;
    player.clientId = clientId;
    player.networkId = netId;
    player.name = name;
    player.score = 0;
    player.connected = true;
    player.lastActivity = std::chrono::steady_clock::now();
    player.playerIndex = playerIndex;

    _players[clientId] = player;

    broadcastEntitySpawn(netId, network::payload::EntityType::PLAYER, config::PLAYER_SPAWN_X,
                         spawnY, 0, 0, config::PLAYER_MAX_HEALTH, 0.0f, 0.0f, playerIndex);

    auto ack = network::PacketBuilder::connectAck(clientId, config::TICK_RATE);
    this->send(clientId, ack);

    std::cout << "[RTypeServer] Player '" << name << "' spawned (netId=" << netId
              << ", index=" << (int)playerIndex << ")" << std::endl;
}

void RTypeServer::killPlayer(uint32_t playerNetId) {
    auto *player = getPlayerByNetworkId(playerNetId);
    if (!player)
        return;
    std::cout << "[RTypeServer] Player '" << player->name << "' killed" << std::endl;
    destroyEntity(playerNetId);

    if (isEndlessMode() && getAlivePlayerCount() > 0) {
        float respawnDelay = calculateRespawnDelay();
        _deadPlayers.push_back({player->clientId, player->name, respawnDelay, respawnDelay});
        std::cout << "[RTypeServer] Player '" << player->name
                  << "' queued for respawn in " << respawnDelay << "s" << std::endl;
        broadcastRespawnCountdown(player->clientId, respawnDelay, respawnDelay);
    }
    player->connected = false;
}

float RTypeServer::calculateRespawnDelay() const {
    uint32_t waveNumber = _waveManager.getEndlessWaveNumber();
    float delay = BASE_RESPAWN_DELAY + (waveNumber - 1) * RESPAWN_DELAY_INCREMENT;
    return std::min(delay, MAX_RESPAWN_DELAY);
}

void RTypeServer::addScore(uint32_t playerNetId, uint32_t points) {
    auto *player = getPlayerByNetworkId(playerNetId);
    if (!player)
        return;
    player->score += points;
    broadcastScoreUpdate(playerNetId, player->score);
}

PlayerData *RTypeServer::getPlayerByNetworkId(uint32_t networkId) {
    for (auto &[clientId, player] : _players) {
        if (player.networkId == networkId)
            return &player;
    }
    return nullptr;
}

PlayerData *RTypeServer::getPlayerByClientId(network::ClientId clientId) {
    auto it = _players.find(clientId);
    return (it != _players.end()) ? &it->second : nullptr;
}

uint32_t RTypeServer::getTotalScore() const {
    uint32_t total = 0;
    for (const auto &[clientId, player] : _players)
        total += player.score;
    return total;
}

uint8_t RTypeServer::getAlivePlayerCount() const {
    uint8_t count = 0;
    for (const auto &[clientId, player] : _players) {
        if (findEntityByNetworkId(player.networkId) != SIZE_MAX)
            count++;
    }
    return count;
}

void RTypeServer::broadcastEntitySpawn(uint32_t netId, network::payload::EntityType type, float x,
                                       float y, float vx, float vy, int32_t health, float width,
                                       float height, uint8_t playerIndex) {
    auto packet = network::PacketBuilder::entitySpawn(netId, type, x, y, vx, vy, health, width,
                                                      height, playerIndex);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::broadcastEntityDestroy(uint32_t netId) {
    auto packet = network::PacketBuilder::entityDestroy(netId);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::broadcastEntityPosition(uint32_t netId, float x, float y, float vx, float vy) {
    auto packet = network::PacketBuilder::entityPosition(netId, x, y, vx, vy);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::broadcastEntityHealth(uint32_t netId, int32_t current, int32_t max) {
    auto packet = network::PacketBuilder::entityHealth(netId, current, max);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::broadcastScoreUpdate(uint32_t playerNetId, uint32_t score) {
    auto packet = network::PacketBuilder::scoreUpdate(playerNetId, score);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::broadcastGameStart() {
    auto packet =
        network::PacketBuilder::gameStart(_levelId, config::MAX_PLAYERS, _connectedPlayers, _seed);
    this->broadcast(packet);
}

uint8_t RTypeServer::collectPlayerScores(uint32_t outScores[4]) const {
    outScores[0] = outScores[1] = outScores[2] = outScores[3] = 0;
    uint8_t count = 0;
    for (const auto &[clientId, player] : _players) {
        if (count < 4) {
            outScores[count] = player.score;
            count++;
        }
    }
    return count;
}

void RTypeServer::broadcastGameEnd(bool victory) {
    uint32_t scores[4];
    uint8_t playerCount = collectPlayerScores(scores);

    // For endless mode, include wave reached and survival time
    bool endlessMode = isEndlessMode();
    uint32_t waveReached = endlessMode ? _waveManager.getEndlessWaveNumber() : 0;
    float survivalTime = endlessMode ? _gameTime : 0.0f;

    auto packet =
        network::PacketBuilder::gameEnd(victory, getTotalScore(), static_cast<uint32_t>(_gameTime),
                                        playerCount, scores[0], scores[1], scores[2], scores[3],
                                        endlessMode, waveReached, survivalTime);
    this->broadcast(packet);

    std::cout << "[RTypeServer] Game ended! Victory: " << (victory ? "YES" : "NO") << std::endl;
    if (endlessMode) {
        std::cout << "[RTypeServer] Endless Mode - Wave: " << waveReached
                  << ", Survival Time: " << survivalTime << "s" << std::endl;
    }
    for (const auto &[clientId, player] : _players) {
        std::cout << "  " << player.name << ": " << player.score << " pts" << std::endl;
    }
}

void RTypeServer::broadcastLevelTransition(uint8_t completedLevel, uint8_t nextLevel) {
    uint32_t scores[4];
    collectPlayerScores(scores);

    auto packet = network::PacketBuilder::levelTransition(completedLevel, nextLevel, scores[0],
                                                          scores[1], scores[2], scores[3]);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);

    std::cout << "[RTypeServer] Broadcasting level transition: Level " << (int)completedLevel
              << " -> " << (int)nextLevel << std::endl;
    for (const auto &[clientId, player] : _players) {
        std::cout << "  " << player.name << ": " << player.score << " pts" << std::endl;
    }
}

void RTypeServer::broadcastWorldUpdate(
    const std::vector<network::payload::WorldUpdateEntry> &entries) {
    auto packet = network::PacketBuilder::worldUpdate(entries);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::sendGameStateToClient(network::ClientId clientId) {
    auto &positions = _registry.get_components<ecs::component::Position>();
    auto &velocities = _registry.get_components<ecs::component::Velocity>();
    auto &healths = _registry.get_components<ecs::component::Health>();

    for (const auto &[netId, entity] : _networkToEntity) {
        if (entity >= positions.size() || !positions[entity].has_value())
            continue;

        float vx = 0, vy = 0;
        int32_t health = 100;

        if (entity < velocities.size() && velocities[entity].has_value()) {
            vx = velocities[entity]->x;
            vy = velocities[entity]->y;
        }
        if (entity < healths.size() && healths[entity].has_value()) {
            health = healths[entity]->current;
        }

        auto type = _entityTypes.count(netId) ? _entityTypes.at(netId)
                                              : network::payload::EntityType::PLAYER;

        auto packet = network::PacketBuilder::entitySpawn(netId, type, positions[entity]->x,
                                                          positions[entity]->y, vx, vy, health);
        this->send(clientId, packet);
    }

    for (const auto &[cid, player] : _players) {
        auto packet = network::PacketBuilder::scoreUpdate(player.networkId, player.score);
        this->send(clientId, packet);
    }
}

size_t RTypeServer::findEntityByNetworkId(uint32_t networkId) const {
    auto it = _networkToEntity.find(networkId);
    return (it != _networkToEntity.end()) ? it->second : SIZE_MAX;
}

void RTypeServer::spawnObstacle(const ObstacleSpawn &obs) {
    size_t entity = _registry.spawn_entity();
    uint32_t netId = _nextNetworkId++;

    _registry.add_component(entity, ecs::component::Position{obs.x, obs.y});
    _registry.add_component(entity, ecs::component::Velocity{config::OBSTACLE_SPEED, 0});
    _registry.add_component(entity, ecs::component::Health{obs.health, obs.health});
    _registry.add_component(entity, ecs::component::NetworkId{netId});
    _registry.add_component(entity, ecs::component::EntityTypeComp{obs.type});
    _registry.add_component(entity, ecs::component::Collision{obs.width, obs.height});

    if (obs.type == network::payload::EntityType::OBSTACLE) {
        _registry.add_component(entity, ecs::component::Destructible{});
    }

    _networkToEntity[netId] = entity;
    _entityTypes[netId] = obs.type;

    broadcastEntitySpawn(netId, obs.type, obs.x, obs.y, config::OBSTACLE_SPEED, 0, obs.health,
                         obs.width, obs.height);
}

void RTypeServer::loadNextLevel() {
    struct PodInfo {
        network::ClientId ownerClientId;
        bool isCollected;
        bool isAttached;
    };
    std::vector<PodInfo> podsToRestore;

    auto &podStates = _registry.get_components<ecs::component::PodState>();
    auto &entityTypes = _registry.get_components<ecs::component::EntityTypeComp>();

    for (const auto &[netId, type] : _entityTypes) {
        if (type == network::payload::EntityType::POD) {
            size_t entity = findEntityByNetworkId(netId);
            if (entity != SIZE_MAX && entity < podStates.size() && podStates[entity].has_value()) {
                auto &podState = podStates[entity].value();
                if (podState.isCollected) {
                    for (const auto &[clientId, player] : _players) {
                        if (player.networkId == podState.ownerNetId) {
                            podsToRestore.push_back(
                                {clientId, podState.isCollected, podState.isAttached});
                            break;
                        }
                    }
                }
            }
        }
    }

    std::vector<uint32_t> entitiesToRemove;
    for (const auto &[netId, type] : _entityTypes) {
        if (type != network::payload::EntityType::PLAYER) {
            entitiesToRemove.push_back(netId);
        }
    }

    for (uint32_t netId : entitiesToRemove) {
        destroyEntity(netId);
    }

    for (auto &[clientId, player] : _players) {
        float spawnY =
            config::PLAYER_SPAWN_Y_START + player.playerIndex * config::PLAYER_SPAWN_Y_OFFSET;
        size_t entity = findEntityByNetworkId(player.networkId);

        if (entity != SIZE_MAX) {
            auto &positions = _registry.get_components<ecs::component::Position>();
            auto &velocities = _registry.get_components<ecs::component::Velocity>();
            auto &healths = _registry.get_components<ecs::component::Health>();

            if (entity < positions.size() && positions[entity].has_value()) {
                positions[entity]->x = config::PLAYER_SPAWN_X;
                positions[entity]->y = spawnY;
            }
            if (entity < velocities.size() && velocities[entity].has_value()) {
                velocities[entity]->x = 0;
                velocities[entity]->y = 0;
            }
            if (entity < healths.size() && healths[entity].has_value()) {
                healths[entity]->current = healths[entity]->max;
            }

            broadcastEntityPosition(player.networkId, config::PLAYER_SPAWN_X, spawnY, 0, 0);
            broadcastEntityHealth(player.networkId, config::PLAYER_MAX_HEALTH,
                                  config::PLAYER_MAX_HEALTH);
        } else {
            size_t newEntity = _registry.spawn_entity();
            uint32_t newNetId = _nextNetworkId++;

            _registry.add_component(newEntity,
                                    ecs::component::Position{config::PLAYER_SPAWN_X, spawnY});
            _registry.add_component(newEntity, ecs::component::Velocity{0, 0});
            _registry.add_component(newEntity, ecs::component::Health{config::PLAYER_MAX_HEALTH,
                                                                      config::PLAYER_MAX_HEALTH});
            _registry.add_component(newEntity, ecs::component::NetworkId{newNetId});
            _registry.add_component(
                newEntity, ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
            _registry.add_component(
                newEntity, ecs::component::Collision{config::PLAYER_WIDTH, config::PLAYER_HEIGHT});
            _registry.add_component(newEntity, ecs::component::Input{});
            _registry.add_component(newEntity,
                                    ecs::component::FireCooldown{config::PLAYER_FIRE_COOLDOWN});

            _networkToEntity[newNetId] = newEntity;
            _entityTypes[newNetId] = network::payload::EntityType::PLAYER;

            player.networkId = newNetId;
            player.connected = true;

            broadcastEntitySpawn(newNetId, network::payload::EntityType::PLAYER,
                                 config::PLAYER_SPAWN_X, spawnY, 0, 0, config::PLAYER_MAX_HEALTH,
                                 0.0f, 0.0f, player.playerIndex);

            std::cout << "[RTypeServer] Player '" << player.name
                      << "' respawned (netId=" << newNetId << ", index=" << (int)player.playerIndex
                      << ")" << std::endl;
        }
    }

    _levelId++;
    _waveManager.loadLevel(_levelId);
    _bossSpawned = false;
    _context.levelComplete = false;

    for (const auto &podInfo : podsToRestore) {
        auto it = _players.find(podInfo.ownerClientId);
        if (it == _players.end())
            continue;

        const auto &player = it->second;
        size_t ownerEntity = findEntityByNetworkId(player.networkId);

        if (ownerEntity != SIZE_MAX) {
            auto &positions = _registry.get_components<ecs::component::Position>();
            float podX = config::PLAYER_SPAWN_X - 50.0f;
            float podY = config::PLAYER_SPAWN_Y_START;

            if (ownerEntity < positions.size() && positions[ownerEntity].has_value()) {
                podX = positions[ownerEntity]->x - 50.0f;
                podY = positions[ownerEntity]->y;
            }

            uint32_t podNetId = spawnEntity(podX, podY, network::payload::EntityType::POD, 0, 0,
                                            config::POD_MAX_HEALTH);
            size_t podEntity = findEntityByNetworkId(podNetId);
            if (podEntity != SIZE_MAX) {
                _registry.add_component<ecs::component::PodState>(
                    podEntity, ecs::component::PodState(player.networkId, podInfo.isCollected,
                                                        podInfo.isAttached));
            }
        }
    }

    _context.gameState = GameState::RUNNING;
    broadcastGameStart();
    std::cout << "[RTypeServer] Loaded level " << (int)_levelId << std::endl;
}

void RTypeServer::handlePlayerReady(network::ClientId clientId, bool ready) {
    if (_context.gameState != GameState::LEVEL_TRANSITION)
        return;

    auto it = _players.find(clientId);
    if (it != _players.end()) {
        it->second.readyForNextLevel = ready;
        std::cout << "[RTypeServer] Player '" << it->second.name << "' is "
                  << (ready ? "ready" : "not ready") << " for next level" << std::endl;
        broadcastReadyStatus();
    }
}

void RTypeServer::handlePlayerLeave(network::ClientId clientId) {
    std::cout << "[RTypeServer] Player " << clientId << " chose to leave" << std::endl;

    auto it = _players.find(clientId);
    if (it != _players.end()) {
        destroyEntity(it->second.networkId);
        _players.erase(it);
        _connectedPlayers--;
    }

    if (_players.empty()) {
        _context.gameState = GameState::ENDED;
    } else {
        broadcastReadyStatus();
    }
}

bool RTypeServer::areAllPlayersReady() const {
    if (_players.empty())
        return false;

    for (const auto &[clientId, player] : _players) {
        if (!player.readyForNextLevel)
            return false;
    }
    return true;
}

void RTypeServer::resetPlayersReady() {
    for (auto &[clientId, player] : _players) {
        player.readyForNextLevel = false;
    }
}

void RTypeServer::broadcastReadyStatus() {
    bool readyStates[4] = {false, false, false, false};
    uint8_t playerCount = 0;
    uint8_t readyCount = 0;

    int idx = 0;
    for (const auto &[clientId, player] : _players) {
        if (idx < 4) {
            readyStates[idx] = player.readyForNextLevel;
            if (player.readyForNextLevel)
                readyCount++;
            playerCount++;
            idx++;
        }
    }

    auto packet = network::PacketBuilder::readyStatus(
        playerCount, readyCount, readyStates[0], readyStates[1], readyStates[2], readyStates[3]);
    packet.setSequence(++_serverSequence);
    this->broadcast(packet);
}

void RTypeServer::updateDeadPlayerRespawns(float deltaTime) {
    if (_deadPlayers.empty())
        return;

    if (getAlivePlayerCount() == 0) {
        _deadPlayers.clear();
        return;
    }

    for (auto it = _deadPlayers.begin(); it != _deadPlayers.end();) {
        it->respawnTimer -= deltaTime;
        if (it->respawnTimer <= 0.0f) {
            respawnPlayer(it->clientId, it->name);
            broadcastRespawnCountdown(it->clientId, 0.0f, it->initialRespawnTime);
            it = _deadPlayers.erase(it);
        } else {
            broadcastRespawnCountdown(it->clientId, it->respawnTimer, it->initialRespawnTime);
            ++it;
        }
    }
}

void RTypeServer::broadcastRespawnCountdown(network::ClientId clientId, float timeRemaining, float totalTime) {
    auto packet = network::PacketBuilder::respawnCountdown(timeRemaining, totalTime);
    packet.setSequence(++_serverSequence);
    this->send(clientId, packet);
}

void RTypeServer::respawnPlayer(network::ClientId clientId, const std::string &name) {
    auto it = _players.find(clientId);
    if (it == _players.end())
        return;

    auto &player = it->second;
    float spawnY = config::PLAYER_SPAWN_Y_START + player.playerIndex * config::PLAYER_SPAWN_Y_OFFSET;

    size_t entity = _registry.spawn_entity();
    uint32_t netId = _nextNetworkId++;

    _registry.add_component(entity, ecs::component::Position{config::PLAYER_SPAWN_X, spawnY});
    _registry.add_component(entity, ecs::component::Velocity{0, 0});
    _registry.add_component(
        entity, ecs::component::Health{config::PLAYER_MAX_HEALTH, config::PLAYER_MAX_HEALTH});
    _registry.add_component(entity, ecs::component::NetworkId{netId});
    _registry.add_component(entity,
                            ecs::component::EntityTypeComp{network::payload::EntityType::PLAYER});
    _registry.add_component(entity,
                            ecs::component::Collision{config::PLAYER_WIDTH, config::PLAYER_HEIGHT});
    _registry.add_component(entity, ecs::component::Input{});
    _registry.add_component(entity, ecs::component::FireCooldown{config::PLAYER_FIRE_COOLDOWN});

    _networkToEntity[netId] = entity;
    _entityTypes[netId] = network::payload::EntityType::PLAYER;

    player.networkId = netId;
    player.connected = true;

    broadcastEntitySpawn(netId, network::payload::EntityType::PLAYER, config::PLAYER_SPAWN_X,
                         spawnY, 0, 0, config::PLAYER_MAX_HEALTH, 0.0f, 0.0f, player.playerIndex);

    std::cout << "[RTypeServer] Player '" << name << "' respawned in endless mode (netId=" << netId
              << ")" << std::endl;
}

} // namespace rtype