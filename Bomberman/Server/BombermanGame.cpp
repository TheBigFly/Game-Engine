/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** BombermanGame - Main game server using ECS (Implementation)
*/

#include "BombermanGame.hpp"
#include "GameConfig.hpp"
#include <random>

namespace bomberman {

BombermanGame::BombermanGame() {
    for (uint8_t x = 0; x < network::bomberman::MAP_WIDTH; ++x) {
        for (uint8_t y = 0; y < network::bomberman::MAP_HEIGHT; ++y) {
            _context.map[x][y] = network::bomberman::CellType::EMPTY;
            _context.powerupMap[x][y] = false;
        }
    }
    _context.players = &_players;
    registerComponents();
    initializeSystems();
}

void BombermanGame::registerComponents() {
    _registry.register_component<ecs::component::GridPosition>();
    _registry.register_component<ecs::component::NetworkId>();
    _registry.register_component<ecs::component::Health>();
    _registry.register_component<ecs::component::Owner>();
    _registry.register_component<ecs::component::Lifetime>();
    _registry.register_component<ecs::component::Destructible>();
    _registry.register_component<ecs::component::BombermanEntityType>();
    _registry.register_component<ecs::component::BombermanPlayer>();
    _registry.register_component<ecs::component::BombermanBomb>();
    _registry.register_component<ecs::component::BombermanExplosion>();
}

void BombermanGame::initializeSystems() {
    _playerMovement = std::make_shared<system::PlayerMovement>(_context);
    _bombUpdate = std::make_shared<system::BombUpdate>(_context);
    _explosionProcessing = std::make_shared<system::ExplosionProcessing>(_context);
    _powerupCollection = std::make_shared<system::PowerupCollection>(_context);
    _gameRules = std::make_shared<system::GameRules>(_context);

    auto &systemManager = _registry.get_system_manager();
    systemManager.add_system(_playerMovement);
    systemManager.add_system(_bombUpdate);
    systemManager.add_system(_explosionProcessing);
    systemManager.add_system(_powerupCollection);
    systemManager.add_system(_gameRules);
}

void BombermanGame::initializeMap() {
    for (uint8_t x = 0; x < config::MAP_WIDTH; ++x) {
        for (uint8_t y = 0; y < config::MAP_HEIGHT; ++y) {
            if (x == 0 || x == config::MAP_WIDTH - 1 || y == 0 || y == config::MAP_HEIGHT - 1) {
                _context.map[x][y] = network::bomberman::CellType::WALL_INDESTRUCTIBLE;
            } else if (x % 2 == 0 && y % 2 == 0) {
                _context.map[x][y] = network::bomberman::CellType::WALL_INDESTRUCTIBLE;
            } else {
                _context.map[x][y] = network::bomberman::CellType::EMPTY;
            }
            _context.powerupMap[x][y] = false;
        }
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (uint8_t x = 1; x < config::MAP_WIDTH - 1; ++x) {
        for (uint8_t y = 1; y < config::MAP_HEIGHT - 1; ++y) {
            if (_context.map[x][y] != network::bomberman::CellType::EMPTY)
                continue;

            bool nearSpawn = false;
            for (uint8_t i = 0; i < config::MAX_PLAYERS; ++i) {
                uint8_t sx = config::PLAYER_SPAWNS[i].x;
                uint8_t sy = config::PLAYER_SPAWNS[i].y;
                int dx = std::abs(static_cast<int>(x) - static_cast<int>(sx));
                int dy = std::abs(static_cast<int>(y) - static_cast<int>(sy));
                if (dx + dy <= config::SPAWN_PROTECTION_DISTANCE) {
                    nearSpawn = true;
                    break;
                }
            }

            if (!nearSpawn && dis(gen) < config::WALL_SPAWN_CHANCE) {
                _context.map[x][y] = network::bomberman::CellType::WALL_DESTRUCTIBLE;
            }
        }
    }

    std::cout << "[BombermanGame] Map initialized" << std::endl;
}

void BombermanGame::setExpectedPlayers(const std::vector<std::string> &playerNames) {
    _expectedPlayers = playerNames;
    std::cout << "[BombermanGame] Expecting " << playerNames.size() << " players" << std::endl;
}

bool BombermanGame::start(uint16_t port) {
    if (!network::AsioServer::start(port))
        return false;

    initializeMap();
    _context.gameState = GameState::WAITING_PLAYERS;
    _context.remainingTime = network::bomberman::GAME_DURATION_SECONDS;

    std::cout << "[BombermanGame] Started on port " << port << std::endl;
    return true;
}

void BombermanGame::stop() {
    network::AsioServer::stop();
    std::cout << "[BombermanGame] Stopped" << std::endl;
}

bool BombermanGame::isRunning() const {
    return network::AsioServer::isRunning() && _context.gameState != GameState::ENDED;
}

void BombermanGame::update(float deltaTime) {
    this->poll();

    _context.deltaTime = deltaTime;
    _context.clearRequests();

    // Update player timers
    for (auto &[clientId, playerData] : _players) {
        if (playerData.moveCooldown > 0) {
            playerData.moveCooldown -= deltaTime;
        }
        if (playerData.invincibilityTime > 0) {
            playerData.invincibilityTime -= deltaTime;
        }
    }

    switch (_context.gameState) {
        case GameState::WAITING_PLAYERS:
            if (_expectedPlayers.empty() && _connectedPlayers >= 2) {
                _context.gameState = GameState::RUNNING;
                broadcastGameStart();
                std::cout << "[BombermanGame] Game starting with " << (int)_connectedPlayers
                          << " players" << std::endl;
            } else if (!_expectedPlayers.empty() && _connectedPlayers >= _expectedPlayers.size()) {
                _context.gameState = GameState::RUNNING;
                broadcastGameStart();
                std::cout << "[BombermanGame] Game starting with all expected players" << std::endl;
            }
            break;

        case GameState::RUNNING:
            runSystems();
            processSystemRequests();
            processDestroyRequests();

            _gameStateUpdateTimer += deltaTime;
            if (_gameStateUpdateTimer >= config::GAME_STATE_UPDATE_INTERVAL) {
                _gameStateUpdateTimer = 0;
                broadcastGameState();
            }

            if (_context.gameEndRequested) {
                broadcastGameEnd();
                if (_gameEndCallback) {
                    _gameEndCallback(_context.winnerId, _context.isTimeoutWin,
                                     _context.winnerLives);
                }
            }
            break;

        case GameState::ENDED:
            break;
    }
}

void BombermanGame::runSystems() { _registry.get_system_manager().run(_registry); }

void BombermanGame::processSystemRequests() {
    for (const auto &req : _context.bombExplodeRequests) {
        spawnExplosion(req.gridX, req.gridY, req.rangeUp, req.rangeDown, req.rangeLeft,
                       req.rangeRight);
        broadcastBombExplode(req);
    }

    for (const auto &req : _context.playerHitRequests) {
        broadcastPlayerHit(req);
    }

    for (const auto &req : _context.playerEliminatedRequests) {
        broadcastPlayerEliminated(req);
    }

    for (const auto &req : _context.wallDestroyedRequests) {
        broadcastWallDestroyed(req);
    }

    for (const auto &req : _context.powerupSpawnRequests) {
        broadcastPowerupSpawn(req);
    }

    for (const auto &req : _context.powerupCollectedRequests) {
        broadcastPowerupCollected(req);
    }

    for (const auto &update : _context.playerStateUpdates) {
        size_t entityId = findPlayerEntityByPlayerId(update.playerId);
        if (entityId != SIZE_MAX) {
            broadcastPlayerState(entityId);
        }
    }
}

void BombermanGame::processDestroyRequests() {
    for (size_t entityId : _context.entitiesToDestroy) {
        _registry.kill_entity(entityId);
    }
}

void BombermanGame::onClientConnect(network::ClientId clientId) {
    std::cout << "[BombermanGame] Client " << clientId << " connected" << std::endl;

    std::string playerName = "Player" + std::to_string(_nextPlayerId + 1);
    if (_nextPlayerId < _expectedPlayers.size()) {
        playerName = _expectedPlayers[_nextPlayerId];
    }

    size_t entityId = spawnPlayer(clientId, playerName);
    if (entityId != SIZE_MAX) {
        _connectedPlayers++;
    }
}

void BombermanGame::onClientDisconnect(network::ClientId clientId) {
    std::cout << "[BombermanGame] Client " << clientId << " disconnected" << std::endl;

    size_t entityId = findPlayerEntityByClientId(clientId);
    if (entityId != SIZE_MAX) {
        auto &destructibles = _registry.get_components<ecs::component::Destructible>();
        if (entityId < destructibles.size() && destructibles[entityId].has_value()) {
            destructibles[entityId]->isAlive = false;
        }
        _connectedPlayers--;
    }

    // Cleanup player data and mappings
    auto it = _players.find(clientId);
    if (it != _players.end()) {
        uint8_t playerId = it->second.playerId;
        _playerIdToEntity.erase(playerId);
        _players.erase(it); // Remove completely to prevent memory leak
    }
    _clientToEntity.erase(clientId);
}

void BombermanGame::onClientReceive(network::ClientId clientId, const network::Packet &packet) {
    network::Packet pkt = packet;
    auto type = static_cast<network::bomberman::PacketType>(static_cast<uint8_t>(pkt.getType()));

    switch (type) {
        case network::bomberman::PacketType::BM_PLAYER_INPUT:
            handlePlayerInput(clientId, pkt);
            break;
        case network::bomberman::PacketType::BM_PING:
            handlePing(clientId, pkt);
            break;
        default:
            break;
    }

    PlayerData *playerData = getPlayerByClientId(clientId);
    if (playerData) {
        playerData->lastActivity = std::chrono::steady_clock::now();
    }
}

void BombermanGame::onServerError(const std::string &error) {
    std::cerr << "[BombermanGame] Network error: " << error << std::endl;
}

size_t BombermanGame::spawnPlayer(network::ClientId clientId, const std::string &name) {
    if (_nextPlayerId >= config::MAX_PLAYERS) {
        std::cerr << "[BombermanGame] Cannot spawn more than " << (int)config::MAX_PLAYERS
                  << " players" << std::endl;
        return SIZE_MAX;
    }

    size_t entityId = _registry.spawn_entity();

    uint8_t playerId = _nextPlayerId;
    uint8_t spawnX = config::PLAYER_SPAWNS[playerId].x;
    uint8_t spawnY = config::PLAYER_SPAWNS[playerId].y;

    _registry.add_component(entityId, ecs::component::GridPosition{spawnX, spawnY});
    _registry.add_component(entityId, ecs::component::NetworkId{playerId});
    _registry.add_component(entityId,
                            ecs::component::Health{config::INITIAL_LIVES, config::INITIAL_LIVES});
    _registry.add_component(entityId, ecs::component::Destructible{true});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::PLAYER});
    _registry.add_component(entityId,
                            ecs::component::BombermanPlayer{config::INITIAL_MAX_BOMBS, 0});

    PlayerData playerData;
    playerData.clientId = clientId;
    playerData.playerId = playerId;
    playerData.name = name;
    playerData.connected = true;
    playerData.lastActivity = std::chrono::steady_clock::now();
    playerData.lastInputSequence = 0;
    _players[clientId] = playerData;

    _clientToEntity[clientId] = entityId;
    _playerIdToEntity[playerId] = entityId;
    _nextPlayerId++;

    network::Packet connectAckPacket(network::PacketType::CONNECT_ACK);
    connectAckPacket.setClientId(clientId);
    sendPacket(clientId, connectAckPacket);

    broadcastMapInit(clientId);

    network::bomberman::ConnectAck ack;
    ack.playerId = playerId;
    ack.success = 1;
    auto packet = createPacket(network::bomberman::PacketType::BM_CONNECT_ACK);
    packet << ack;
    sendPacket(clientId, packet);

    broadcastPlayerState(entityId);

    std::cout << "[BombermanGame] Player '" << name << "' spawned at (" << (int)spawnX << ", "
              << (int)spawnY << ")" << std::endl;

    return entityId;
}

size_t BombermanGame::spawnBomb(uint8_t ownerId, uint8_t gridX, uint8_t gridY, uint8_t range) {
    size_t entityId = _registry.spawn_entity();

    uint16_t bombId = _context.nextBombId++;

    _registry.add_component(entityId, ecs::component::GridPosition{gridX, gridY});
    _registry.add_component(entityId, ecs::component::NetworkId{bombId});
    _registry.add_component(entityId, ecs::component::Owner{ownerId});
    _registry.add_component(entityId, ecs::component::Lifetime{config::BOMB_FUSE_TIME, 0.0f});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::BOMB});
    _registry.add_component(entityId, ecs::component::BombermanBomb{range});

    system::BombSpawnRequest req;
    req.bombId = bombId;
    req.ownerId = ownerId;
    req.gridX = gridX;
    req.gridY = gridY;
    broadcastBombSpawn(req);

    std::cout << "[BombermanGame] Bomb spawned at (" << (int)gridX << ", " << (int)gridY << ")"
              << std::endl;

    return entityId;
}

size_t BombermanGame::spawnExplosion(uint8_t gridX, uint8_t gridY, uint8_t rangeUp,
                                     uint8_t rangeDown, uint8_t rangeLeft, uint8_t rangeRight) {
    size_t entityId = _registry.spawn_entity();

    _registry.add_component(entityId, ecs::component::GridPosition{gridX, gridY});
    _registry.add_component(entityId, ecs::component::Lifetime{0.5f, 0.0f});
    _registry.add_component(
        entityId, ecs::component::BombermanEntityType{network::bomberman::EntityType::EXPLOSION});
    _registry.add_component(
        entityId, ecs::component::BombermanExplosion{rangeUp, rangeDown, rangeLeft, rangeRight});

    return entityId;
}

void BombermanGame::handlePlayerInput(network::ClientId clientId, network::Packet &packet) {
    if (_context.gameState != GameState::RUNNING)
        return;

    network::bomberman::PlayerInput input;
    packet >> input;

    PlayerData *playerData = getPlayerByClientId(clientId);
    if (!playerData)
        return;

    size_t entityId = findPlayerEntityByClientId(clientId);
    if (entityId == SIZE_MAX)
        return;

    auto &destructibles = _registry.get_components<ecs::component::Destructible>();
    if (entityId >= destructibles.size() || !destructibles[entityId].has_value())
        return;
    if (!destructibles[entityId]->isAlive)
        return;

    if (input.sequence <= playerData->lastInputSequence && playerData->lastInputSequence != 0) {
        return;
    }
    playerData->lastInputSequence = input.sequence;

    playerData->pendingDirX = config::clampDirection(input.dirX);
    playerData->pendingDirY = config::clampDirection(input.dirY);
    playerData->pendingPlaceBomb = input.placeBomb != 0;
    playerData->pendingDash = input.dash != 0;

    if (playerData->pendingPlaceBomb) {
        processPlaceBomb(entityId);
        playerData->pendingPlaceBomb = false;
    }
}

void BombermanGame::processPlaceBomb(size_t playerEntity) {
    auto &players = _registry.get_components<ecs::component::BombermanPlayer>();
    auto &gridPositions = _registry.get_components<ecs::component::GridPosition>();
    auto &networkIds = _registry.get_components<ecs::component::NetworkId>();

    if (playerEntity >= players.size() || !players[playerEntity].has_value())
        return;
    if (playerEntity >= gridPositions.size() || !gridPositions[playerEntity].has_value())
        return;
    if (playerEntity >= networkIds.size() || !networkIds[playerEntity].has_value())
        return;

    auto &player = players[playerEntity].value();
    auto &gridPos = gridPositions[playerEntity].value();
    uint8_t playerId = static_cast<uint8_t>(networkIds[playerEntity]->id);

    if (player.activeBombs >= player.maxBombs) {
        return;
    }

    if (hasBombAt(gridPos.x, gridPos.y))
        return;

    uint8_t bombRange = player.bombRange;
    spawnBomb(playerId, gridPos.x, gridPos.y, bombRange);

    // Re-fetch the reference after spawnBomb, as it may have reallocated the vector
    auto &playersAfter = _registry.get_components<ecs::component::BombermanPlayer>();
    if (playerEntity < playersAfter.size() && playersAfter[playerEntity].has_value()) {
        playersAfter[playerEntity]->activeBombs++;
    }
}

void BombermanGame::handlePing(network::ClientId clientId, network::Packet &packet) {
    network::bomberman::Ping pingData;
    packet >> pingData;

    uint32_t serverTime =
        static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                  std::chrono::steady_clock::now().time_since_epoch())
                                  .count());

    network::bomberman::Pong pongData;
    pongData.originalTimestamp = pingData.timestamp;
    pongData.serverTimestamp = serverTime;

    auto pongPacket = createPacket(network::bomberman::PacketType::BM_PONG);
    pongPacket << pongData;
    sendPacket(clientId, pongPacket);
}

size_t BombermanGame::findPlayerEntityByClientId(network::ClientId clientId) const {
    auto it = _clientToEntity.find(clientId);
    if (it != _clientToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

size_t BombermanGame::findPlayerEntityByPlayerId(uint8_t playerId) const {
    auto it = _playerIdToEntity.find(playerId);
    if (it != _playerIdToEntity.end()) {
        return it->second;
    }
    return SIZE_MAX;
}

PlayerData *BombermanGame::getPlayerByClientId(network::ClientId clientId) {
    auto it = _players.find(clientId);
    if (it != _players.end()) {
        return &it->second;
    }
    return nullptr;
}

PlayerData *BombermanGame::getPlayerByPlayerId(uint8_t playerId) {
    for (auto &[clientId, data] : _players) {
        if (data.playerId == playerId) {
            return &data;
        }
    }
    return nullptr;
}

bool BombermanGame::hasBombAt(uint8_t gridX, uint8_t gridY) {
    auto &bombs = _registry.get_components<ecs::component::BombermanBomb>();
    auto &gridPositions = _registry.get_components<ecs::component::GridPosition>();

    for (size_t i = 0; i < bombs.size(); ++i) {
        if (!bombs[i].has_value())
            continue;
        if (i >= gridPositions.size() || !gridPositions[i].has_value())
            continue;

        const auto &bomb = bombs[i].value();
        const auto &gridPos = gridPositions[i].value();
        if (gridPos.x == gridX && gridPos.y == gridY && !bomb.exploded) {
            return true;
        }
    }
    return false;
}

void BombermanGame::broadcastMapInit(network::ClientId clientId) {
    network::bomberman::MapInit mapInit;
    mapInit.width = network::bomberman::MAP_WIDTH;
    mapInit.height = network::bomberman::MAP_HEIGHT;

    for (uint8_t x = 0; x < network::bomberman::MAP_WIDTH; ++x) {
        for (uint8_t y = 0; y < network::bomberman::MAP_HEIGHT; ++y) {
            mapInit.cells[y * network::bomberman::MAP_WIDTH + x].type =
                static_cast<uint8_t>(_context.map[x][y]);
        }
    }

    auto packet = createPacket(network::bomberman::PacketType::BM_MAP_INIT);
    packet << mapInit;
    sendPacket(clientId, packet);
}

void BombermanGame::broadcastGameStart() {
    network::bomberman::GameStart gameStart;
    gameStart.playerCount = _connectedPlayers;
    gameStart.localPlayerId = 0;
    gameStart.gameDurationSeconds = network::bomberman::GAME_DURATION_SECONDS;

    auto packet = createPacket(network::bomberman::PacketType::BM_GAME_START);
    packet << gameStart;
    broadcastPacket(packet);

    for (const auto &[clientId, entityId] : _clientToEntity) {
        broadcastPlayerState(entityId);
    }
}

void BombermanGame::broadcastGameState() {
    network::bomberman::GameState gameState;
    gameState.remainingTimeSeconds = static_cast<uint16_t>(_context.remainingTime);

    auto &players = _registry.get_components<ecs::component::BombermanPlayer>();
    auto &gridPositions = _registry.get_components<ecs::component::GridPosition>();
    auto &healths = _registry.get_components<ecs::component::Health>();
    auto &networkIds = _registry.get_components<ecs::component::NetworkId>();
    auto &destructibles = _registry.get_components<ecs::component::Destructible>();

    uint8_t count = 0;
    for (size_t i = 0; i < players.size() && count < 4; ++i) {
        if (!players[i].has_value())
            continue;
        if (i >= gridPositions.size() || !gridPositions[i].has_value())
            continue;
        if (i >= networkIds.size() || !networkIds[i].has_value())
            continue;

        const auto &player = players[i].value();
        const auto &gridPos = gridPositions[i].value();

        gameState.players[count].playerId = static_cast<uint8_t>(networkIds[i]->id);
        gameState.players[count].gridX = gridPos.x;
        gameState.players[count].gridY = gridPos.y;

        if (i < healths.size() && healths[i].has_value()) {
            gameState.players[count].lives = healths[i]->current;
        }

        gameState.players[count].maxBombs = player.maxBombs;
        gameState.players[count].activeBombs = player.activeBombs;

        if (i < destructibles.size() && destructibles[i].has_value()) {
            gameState.players[count].isAlive = destructibles[i]->isAlive ? 1 : 0;
        }

        count++;
    }
    gameState.playerCount = count;

    auto packet = createPacket(network::bomberman::PacketType::BM_GAME_STATE);
    packet << gameState;
    broadcastPacket(packet);
}

void BombermanGame::broadcastPlayerState(size_t entityId) {
    auto &players = _registry.get_components<ecs::component::BombermanPlayer>();
    auto &gridPositions = _registry.get_components<ecs::component::GridPosition>();
    auto &healths = _registry.get_components<ecs::component::Health>();
    auto &networkIds = _registry.get_components<ecs::component::NetworkId>();
    auto &destructibles = _registry.get_components<ecs::component::Destructible>();

    if (entityId >= players.size() || !players[entityId].has_value())
        return;
    if (entityId >= gridPositions.size() || !gridPositions[entityId].has_value())
        return;
    if (entityId >= networkIds.size() || !networkIds[entityId].has_value())
        return;

    const auto &player = players[entityId].value();
    const auto &gridPos = gridPositions[entityId].value();

    network::bomberman::PlayerState state;
    state.playerId = static_cast<uint8_t>(networkIds[entityId]->id);
    state.gridX = gridPos.x;
    state.gridY = gridPos.y;

    if (entityId < healths.size() && healths[entityId].has_value()) {
        state.lives = healths[entityId]->current;
    }

    state.maxBombs = player.maxBombs;
    state.activeBombs = player.activeBombs;

    if (entityId < destructibles.size() && destructibles[entityId].has_value()) {
        state.isAlive = destructibles[entityId]->isAlive ? 1 : 0;
    }

    auto packet = createPacket(network::bomberman::PacketType::BM_PLAYER_STATE);
    packet << state;
    broadcastPacket(packet);
}

void BombermanGame::broadcastBombSpawn(const system::BombSpawnRequest &req) {
    network::bomberman::BombSpawn spawn;
    spawn.bombId = req.bombId;
    spawn.ownerId = req.ownerId;
    spawn.gridX = req.gridX;
    spawn.gridY = req.gridY;

    auto packet = createPacket(network::bomberman::PacketType::BM_BOMB_SPAWN);
    packet << spawn;
    broadcastPacket(packet);
}

void BombermanGame::broadcastBombExplode(const system::BombExplodeRequest &req) {
    network::bomberman::BombExplode explode;
    explode.bombId = req.bombId;
    explode.gridX = req.gridX;
    explode.gridY = req.gridY;
    explode.rangeUp = req.rangeUp;
    explode.rangeDown = req.rangeDown;
    explode.rangeLeft = req.rangeLeft;
    explode.rangeRight = req.rangeRight;

    auto packet = createPacket(network::bomberman::PacketType::BM_BOMB_EXPLODE);
    packet << explode;
    broadcastPacket(packet);
}

void BombermanGame::broadcastPlayerHit(const system::PlayerHitRequest &req) {
    network::bomberman::PlayerHit hit;
    hit.playerId = req.playerId;
    hit.remainingLives = req.remainingLives;

    auto packet = createPacket(network::bomberman::PacketType::BM_PLAYER_HIT);
    packet << hit;
    broadcastPacket(packet);
}

void BombermanGame::broadcastPlayerEliminated(const system::PlayerEliminatedRequest &req) {
    network::bomberman::PlayerEliminated eliminated;
    eliminated.playerId = req.playerId;
    eliminated.killedBy = req.killedBy;

    auto packet = createPacket(network::bomberman::PacketType::BM_PLAYER_ELIMINATED);
    packet << eliminated;
    broadcastPacket(packet);
}

void BombermanGame::broadcastWallDestroyed(const system::WallDestroyedRequest &req) {
    network::bomberman::WallDestroyed destroyed;
    destroyed.gridX = req.gridX;
    destroyed.gridY = req.gridY;
    destroyed.hasPowerup = req.hasPowerup ? 1 : 0;

    auto packet = createPacket(network::bomberman::PacketType::BM_WALL_DESTROYED);
    packet << destroyed;
    broadcastPacket(packet);
}

void BombermanGame::broadcastPowerupSpawn(const system::PowerupSpawnRequest &req) {
    network::bomberman::PowerupSpawn spawn;
    spawn.gridX = req.gridX;
    spawn.gridY = req.gridY;
    spawn.powerupType = req.powerupType;

    auto packet = createPacket(network::bomberman::PacketType::BM_POWERUP_SPAWN);
    packet << spawn;
    broadcastPacket(packet);
}

void BombermanGame::broadcastPowerupCollected(const system::PowerupCollectedRequest &req) {
    network::bomberman::PowerupCollected collected;
    collected.playerId = req.playerId;
    collected.gridX = req.gridX;
    collected.gridY = req.gridY;
    collected.powerupType = req.powerupType;
    collected.newMaxBombs = req.newMaxBombs;
    collected.newBombRange = req.newBombRange;
    collected.newDashRange = req.newDashRange;

    auto packet = createPacket(network::bomberman::PacketType::BM_POWERUP_COLLECTED);
    packet << collected;
    broadcastPacket(packet);
}

void BombermanGame::broadcastGameEnd() {
    network::bomberman::GameEnd end;
    end.winnerId = _context.winnerId;
    end.isTimeout = _context.isTimeoutWin ? 1 : 0;
    end.winnerLives = _context.winnerLives;
    end.isDraw = _context.isDraw ? 1 : 0;

    auto packet = createPacket(network::bomberman::PacketType::BM_GAME_END);
    packet << end;
    broadcastPacket(packet);

    std::cout << "[BombermanGame] Game ended! Winner: Player " << (int)_context.winnerId
              << " (timeout: " << (_context.isTimeoutWin ? "yes" : "no")
              << ", draw: " << (_context.isDraw ? "yes" : "no") << ")" << std::endl;
}

network::Packet BombermanGame::createPacket(network::bomberman::PacketType type) {
    auto packet = network::Packet(static_cast<network::PacketType>(static_cast<uint8_t>(type)));
    packet.setSequence(_serverSequence++);
    return packet;
}

void BombermanGame::sendPacket(network::ClientId clientId, const network::Packet &packet) {
    send(clientId, packet);
}

void BombermanGame::broadcastPacket(const network::Packet &packet) { broadcast(packet); }

} // namespace bomberman
