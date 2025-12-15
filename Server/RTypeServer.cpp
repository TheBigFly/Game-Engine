#include "RTypeServer.hpp"
#include "../Ecs/Systems/Sys_Movement.hpp"

namespace rtype {

    RTypeServer::RTypeServer(network::INetworkFactory& factory)
        : _waveManager(0)
    {
        _network = factory.createServer();

        if (!_network) {
            throw std::runtime_error("[RTypeServer] Failed to create network server");
        }

        registerComponents();

        _enemyAI = std::make_shared<system::EnemyAI>();
        _collision = std::make_shared<system::ServerCollision>();
        _bounds = std::make_shared<system::Bounds>();
        _lifetime = std::make_shared<system::ServerLifetime>();

        _registry.get_system_manager().add_system(std::make_shared<ecs::system::Movement>());

        _enemyAI->setShootCallback([this](uint32_t enemyNetId, float x, float y) {
            spawnEnemyMissile(enemyNetId, x, y);
        });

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
            std::cerr << "[RTypeServer] Network error: " << error << std::endl;
        });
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
    }

    void RTypeServer::setExpectedPlayers(const std::vector<std::string>& playerNames) {
        _expectedPlayers = playerNames;
        std::cout << "[RTypeServer] Expecting " << playerNames.size() << " players" << std::endl;
    }

    void RTypeServer::setLevel(uint8_t levelId) { _levelId = levelId; }

    void RTypeServer::setSeed(uint32_t seed) {
        _seed = seed;
        _waveManager = WaveManager(seed);
    }

    bool RTypeServer::start(uint16_t port) {
        if (!_network->start(port)) return false;

        _waveManager.loadLevel(_levelId);
        _state = GameState::WAITING_PLAYERS;

        std::cout << "[RTypeServer] Started on port " << port << std::endl;
        std::cout << "[RTypeServer] Level: " << (int)_levelId << ", Seed: " << _seed << std::endl;
        return true;
    }

    void RTypeServer::stop() {
        _network->stop();
        std::cout << "[RTypeServer] Stopped" << std::endl;
    }

    bool RTypeServer::isRunning() const {
        return _network->isRunning() && _state != GameState::ENDED;
    }

    void RTypeServer::update(float deltaTime) {
        _network->poll();

        for (auto& [clientId, player] : _players) {
            if (player.fireCooldown > 0) player.fireCooldown -= deltaTime;
        }

        switch (_state) {
            case GameState::WAITING_PLAYERS:
                if (_expectedPlayers.empty() && _connectedPlayers >= 1) {
                    _state = GameState::RUNNING;
                    broadcastGameStart();
                    std::cout << "[RTypeServer] Game starting with " << (int)_connectedPlayers << " players" << std::endl;
                } else if (!_expectedPlayers.empty() && _connectedPlayers >= _expectedPlayers.size()) {
                    _state = GameState::RUNNING;
                    broadcastGameStart();
                    std::cout << "[RTypeServer] Game starting with all expected players" << std::endl;
                }
                break;

            case GameState::RUNNING:
                updateGame(deltaTime);
                break;

            case GameState::VICTORY:
            case GameState::DEFEAT:
                _gameTime += deltaTime;
                if (_gameTime > 5.0f) _state = GameState::ENDED;
                break;

            case GameState::ENDED:
                break;
        }
    }

    void RTypeServer::updateGame(float deltaTime) {
        _gameTime += deltaTime;

        _waveManager.update(deltaTime, [this](network::payload::EntityType type, float x, float y) {
            int32_t health = 50;
            switch (type) {
                case network::payload::EntityType::ENEMY_BASIC: health = config::ENEMY_BASIC_HEALTH; break;
                case network::payload::EntityType::ENEMY_FAST: health = config::ENEMY_FAST_HEALTH; break;
                case network::payload::EntityType::ENEMY_TANK: health = config::ENEMY_TANK_HEALTH; break;
                case network::payload::EntityType::ENEMY_SHOOTER: health = config::ENEMY_SHOOTER_HEALTH; break;
                case network::payload::EntityType::ENEMY_BOSS: health = config::ENEMY_BOSS_HEALTH; break;
                default: break;
            }
            spawnEntity(x, y, type, config::ENEMY_BASIC_SPEED, 0, health);
        });

        updateSystems(deltaTime);
        processCollisions();

        _syncTimer += deltaTime;
        if (_syncTimer >= SYNC_INTERVAL) {
            syncAllPositions();
            _syncTimer = 0.0f;
        }

        checkGameState();
    }

    void RTypeServer::updateSystems(float deltaTime) {
        _enemyAI->setDeltaTime(deltaTime);
        _lifetime->setDeltaTime(deltaTime);

        _registry.get_system_manager().run(_registry);

        _enemyAI->tick_run(_registry);
        _collision->tick_run(_registry);
        _bounds->tick_run(_registry);
        _lifetime->tick_run(_registry);

        for (uint32_t netId : _bounds->getOutOfBoundsEntities()) destroyEntity(netId);
        _bounds->clearOutOfBounds();

        for (uint32_t netId : _lifetime->getExpiredEntities()) destroyEntity(netId);
        _lifetime->clearExpired();
    }

    void RTypeServer::processCollisions() {
        for (const auto& collision : _collision->getCollisions()) {
            if (collision.damageToA > 0) {
                size_t entity = findEntityByNetworkId(collision.entityA_netId);
                if (entity != SIZE_MAX) {
                    auto& healths = _registry.get_components<ecs::component::Health>();
                    if (entity < healths.size() && healths[entity].has_value()) {
                        healths[entity]->current -= collision.damageToA;
                        broadcastEntityHealth(collision.entityA_netId,
                                              healths[entity]->current,
                                              healths[entity]->max);

                        if (healths[entity]->current <= 0) {
                            if (collision.typeA == network::payload::EntityType::PLAYER) {
                                killPlayer(collision.entityA_netId);
                            } else {
                                if (collision.ownerB != 0) {
                                    addScore(collision.ownerB, getScoreForEnemy(collision.typeA));
                                }

                                auto& positions = _registry.get_components<ecs::component::Position>();
                                if (entity < positions.size() && positions[entity].has_value()) {
                                    if (_waveManager.shouldDropPowerup()) {
                                        spawnPowerup(positions[entity]->x, positions[entity]->y);
                                    }
                                }
                                destroyEntity(collision.entityA_netId);
                            }
                        }
                    }
                }
            }

            if (collision.damageToB > 0) {
                size_t entity = findEntityByNetworkId(collision.entityB_netId);
                if (entity != SIZE_MAX) {
                    auto& healths = _registry.get_components<ecs::component::Health>();
                    if (entity < healths.size() && healths[entity].has_value()) {
                        healths[entity]->current -= collision.damageToB;
                        broadcastEntityHealth(collision.entityB_netId,
                                              healths[entity]->current,
                                              healths[entity]->max);

                        if (healths[entity]->current <= 0) {
                            if (collision.typeB == network::payload::EntityType::PLAYER) {
                                killPlayer(collision.entityB_netId);
                            } else {
                                if (collision.ownerA != 0) {
                                    addScore(collision.ownerA, getScoreForEnemy(collision.typeB));
                                }

                                auto& positions = _registry.get_components<ecs::component::Position>();
                                if (entity < positions.size() && positions[entity].has_value()) {
                                    if (_waveManager.shouldDropPowerup()) {
                                        spawnPowerup(positions[entity]->x, positions[entity]->y);
                                    }
                                }
                                destroyEntity(collision.entityB_netId);
                            }
                        }
                    }
                }
            }

            if (collision.destroyA) destroyEntity(collision.entityA_netId);
            if (collision.destroyB) destroyEntity(collision.entityB_netId);

            if ((collision.typeA == network::payload::EntityType::POWERUP_HEALTH &&
                 collision.typeB == network::payload::EntityType::PLAYER) ||
                (collision.typeB == network::payload::EntityType::POWERUP_HEALTH &&
                 collision.typeA == network::payload::EntityType::PLAYER)) {
                uint32_t playerNetId = (collision.typeA == network::payload::EntityType::PLAYER)
                    ? collision.entityA_netId : collision.entityB_netId;
                size_t entity = findEntityByNetworkId(playerNetId);
                if (entity != SIZE_MAX) {
                    auto& healths = _registry.get_components<ecs::component::Health>();
                    if (entity < healths.size() && healths[entity].has_value()) {
                        healths[entity]->current = std::min(
                            healths[entity]->current + config::POWERUP_HEALTH_AMOUNT,
                            healths[entity]->max
                        );
                        broadcastEntityHealth(playerNetId, healths[entity]->current, healths[entity]->max);
                    }
                }
            }
        }
        _collision->clearCollisions();
    }

    void RTypeServer::checkGameState() {
        if (_waveManager.isLevelComplete()) {
            bool hasEnemies = false;
            for (const auto& [netId, type] : _entityTypes) {
                if (type == network::payload::EntityType::ENEMY_BASIC ||
                    type == network::payload::EntityType::ENEMY_FAST ||
                    type == network::payload::EntityType::ENEMY_TANK ||
                    type == network::payload::EntityType::ENEMY_SHOOTER ||
                    type == network::payload::EntityType::ENEMY_BOSS) {
                    hasEnemies = true;
                    break;
                }
            }

            if (!hasEnemies) {
                _state = GameState::VICTORY;
                broadcastGameEnd(true);
                std::cout << "[RTypeServer] VICTORY! Final score: " << getTotalScore() << std::endl;
                return;
            }
        }

        if (getAlivePlayerCount() == 0 && _connectedPlayers > 0) {
            _state = GameState::DEFEAT;
            broadcastGameEnd(false);
            std::cout << "[RTypeServer] DEFEAT! Final score: " << getTotalScore() << std::endl;
        }
    }

    void RTypeServer::onClientConnect(network::ClientId clientId) {
        std::cout << "[RTypeServer] Client " << clientId << " connected" << std::endl;

        std::cout << "[RTypeServer] Determining player name..." << std::endl;
        std::string playerName = "Player" + std::to_string(clientId);
        if (clientId <= _expectedPlayers.size() && clientId > 0) {
            playerName = _expectedPlayers[clientId - 1];
        }
        std::cout << "[RTypeServer] Player name: " << playerName << std::endl;

        std::cout << "[RTypeServer] Calling spawnPlayer()..." << std::endl;
        spawnPlayer(clientId, playerName);
        std::cout << "[RTypeServer] spawnPlayer() returned" << std::endl;

        _connectedPlayers++;
        std::cout << "[RTypeServer] Connected players: " << (int)_connectedPlayers << std::endl;

        std::cout << "[RTypeServer] Calling sendGameStateToClient()..." << std::endl;
        sendGameStateToClient(clientId);
        std::cout << "[RTypeServer] sendGameStateToClient() returned" << std::endl;

        std::cout << "[RTypeServer] onClientConnect() FINISHED for client " << clientId << std::endl;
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

    void RTypeServer::onPacketReceived(network::ClientId clientId, const network::Packet& packet) {
        network::Packet pkt = packet;

        switch (pkt.getType()) {
            case network::PacketType::PLAYER_INPUT:
                handlePlayerInput(clientId, pkt);
                break;
            case network::PacketType::PING:
                handlePing(clientId, pkt);
                break;
            default: break;
        }

        auto it = _players.find(clientId);
        if (it != _players.end()) {
            it->second.lastActivity = std::chrono::steady_clock::now();
        }
    }

    void RTypeServer::handlePlayerInput(network::ClientId clientId, network::Packet& packet) {
        if (_state != GameState::RUNNING) {
            std::cout << "[RTypeServer] handlePlayerInput: state not RUNNING, ignoring input" << std::endl;
            return;
        }

        network::payload::PlayerInput input;
        packet >> input;

        std::cout << "[RTypeServer] Input from client " << clientId << ": moveX=" << (int)input.moveX
                  << " moveY=" << (int)input.moveY << " shoot=" << input.shoot << std::endl;

        auto* player = getPlayerByClientId(clientId);
        if (!player) {
            std::cout << "[RTypeServer] Player not found for clientId " << clientId << std::endl;
            return;
        }

        size_t entity = findEntityByNetworkId(player->networkId);
        if (entity == SIZE_MAX) {
            std::cout << "[RTypeServer] Entity not found for networkId " << player->networkId << std::endl;
            return;
        }

        auto& velocities = _registry.get_components<ecs::component::Velocity>();
        if (entity < velocities.size() && velocities[entity].has_value()) {
            velocities[entity]->x = static_cast<float>(input.moveX) * config::PLAYER_SPEED;
            velocities[entity]->y = static_cast<float>(input.moveY) * config::PLAYER_SPEED;
            std::cout << "[RTypeServer] Set velocity to (" << velocities[entity]->x << ","
                      << velocities[entity]->y << ")" << std::endl;
        }

        if (input.shoot && player->fireCooldown <= 0) {
            spawnPlayerMissile(player->networkId);
            player->fireCooldown = config::PLAYER_FIRE_COOLDOWN;
        }
    }

    void RTypeServer::handlePing(network::ClientId clientId, network::Packet& packet) {
        network::payload::Ping pingData;
        packet >> pingData;

        uint32_t serverTime = static_cast<uint32_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now().time_since_epoch()
            ).count()
        );

        auto pong = network::PacketBuilder::pong(pingData.timestamp, serverTime);
        _network->send(clientId, pong);
    }

    uint32_t RTypeServer::spawnEntity(float x, float y, network::payload::EntityType type,
                                      float vx, float vy, int32_t health, uint32_t ownerId) {
        size_t entity = _registry.spawn_entity();
        uint32_t netId = _nextNetworkId++;

        _registry.add_component(entity, ecs::component::Position{x, y});
        _registry.add_component(entity, ecs::component::Velocity{vx, vy});
        _registry.add_component(entity, ecs::component::Health{health, health});
        _registry.add_component(entity, ecs::component::NetworkId{netId});
        _registry.add_component(entity, ecs::component::EntityTypeComp{type});

        float width = 32.0f, height = 32.0f;
        switch (type) {
            case network::payload::EntityType::PLAYER:
                width = config::PLAYER_WIDTH; height = config::PLAYER_HEIGHT; break;
            case network::payload::EntityType::PLAYER_MISSILE:
            case network::payload::EntityType::ENEMY_MISSILE:
                width = config::MISSILE_WIDTH; height = config::MISSILE_HEIGHT; break;
            case network::payload::EntityType::ENEMY_BOSS:
                width = config::ENEMY_BOSS_WIDTH; height = config::ENEMY_BOSS_HEIGHT; break;
            case network::payload::EntityType::POWERUP_HEALTH:
                width = config::POWERUP_WIDTH; height = config::POWERUP_HEIGHT; break;
            default:
                width = config::ENEMY_BASIC_WIDTH; height = config::ENEMY_BASIC_HEIGHT;
        }
        _registry.add_component(entity, ecs::component::Collision{width, height});

        if (ownerId != 0) {
            _registry.add_component(entity, ecs::component::Owner{ownerId});
        }

        if (type == network::payload::EntityType::PLAYER_MISSILE) {
            _registry.add_component(entity, ecs::component::Damage{config::MISSILE_DAMAGE});
            _registry.add_component(entity, ecs::component::Lifetime{config::MISSILE_LIFETIME});
        }
        else if (type == network::payload::EntityType::ENEMY_MISSILE) {
            _registry.add_component(entity, ecs::component::Damage{config::ENEMY_MISSILE_DAMAGE});
            _registry.add_component(entity, ecs::component::Lifetime{config::MISSILE_LIFETIME});
        }

        _networkToEntity[netId] = entity;
        _entityTypes[netId] = type;

        // Broadcast entity spawn to all clients
        // This is now safe because callbacks are executed in poll() thread, not async handler thread
        broadcastEntitySpawn(netId, type, x, y, vx, vy, health);

        std::cout << "[RTypeServer] spawnEntity() created netId=" << netId << " type=" << static_cast<int>(type) << std::endl;
        return netId;
    }

    void RTypeServer::destroyEntity(uint32_t networkId) {
        size_t entity = findEntityByNetworkId(networkId);
        if (entity == SIZE_MAX) return;

        broadcastEntityDestroy(networkId);
        _registry.kill_entity(entity);
        _networkToEntity.erase(networkId);
        _entityTypes.erase(networkId);
    }

    void RTypeServer::spawnPlayerMissile(uint32_t playerNetId) {
        size_t playerEntity = findEntityByNetworkId(playerNetId);
        if (playerEntity == SIZE_MAX) return;

        auto& positions = _registry.get_components<ecs::component::Position>();
        if (playerEntity >= positions.size() || !positions[playerEntity].has_value()) return;

        float x = positions[playerEntity]->x + config::PLAYER_WIDTH;
        float y = positions[playerEntity]->y + config::PLAYER_HEIGHT / 2.0f - config::MISSILE_HEIGHT / 2.0f;

        spawnEntity(x, y, network::payload::EntityType::PLAYER_MISSILE,
                   config::MISSILE_SPEED, 0, 1, playerNetId);
    }

    void RTypeServer::spawnEnemyMissile(uint32_t enemyNetId, float x, float y) {
        spawnEntity(x, y, network::payload::EntityType::ENEMY_MISSILE,
                   config::ENEMY_MISSILE_SPEED, 0, 1, 0);
    }

    void RTypeServer::spawnPowerup(float x, float y) {
        spawnEntity(x, y, network::payload::EntityType::POWERUP_HEALTH,
                   config::POWERUP_SPEED, 0, 1);
    }

    void RTypeServer::spawnPlayer(network::ClientId clientId, const std::string& name) {
        float spawnY = config::PLAYER_SPAWN_Y_START + _connectedPlayers * config::PLAYER_SPAWN_Y_OFFSET;

        uint32_t netId = spawnEntity(config::PLAYER_SPAWN_X, spawnY,
            network::payload::EntityType::PLAYER, 0, 0, config::PLAYER_MAX_HEALTH);

        PlayerData player;
        player.clientId = clientId;
        player.networkId = netId;
        player.name = name;
        player.score = 0;
        player.fireCooldown = 0;
        player.connected = true;
        player.lastActivity = std::chrono::steady_clock::now();

        _players[clientId] = player;

        // NOTE: Don't send CONNECT_ACK here - it's already sent by AsioServer::handleReceive()
        // Sending it here causes a deadlock because we're inside an async callback
        // auto ack = network::PacketBuilder::connectAck(clientId, config::TICK_RATE);
        // _network->send(clientId, ack);

        std::cout << "[RTypeServer] Player '" << name << "' spawned (netId=" << netId << ")" << std::endl;
    }

    void RTypeServer::killPlayer(uint32_t playerNetId) {
        auto* player = getPlayerByNetworkId(playerNetId);
        if (!player) return;
        std::cout << "[RTypeServer] Player '" << player->name << "' killed" << std::endl;
        destroyEntity(playerNetId);
        player->connected = false;
    }

    void RTypeServer::addScore(uint32_t playerNetId, uint32_t points) {
        auto* player = getPlayerByNetworkId(playerNetId);
        if (!player) return;
        player->score += points;
        broadcastScoreUpdate(playerNetId, player->score);
    }

    PlayerData* RTypeServer::getPlayerByNetworkId(uint32_t networkId) {
        for (auto& [clientId, player] : _players) {
            if (player.networkId == networkId) return &player;
        }
        return nullptr;
    }

    PlayerData* RTypeServer::getPlayerByClientId(network::ClientId clientId) {
        auto it = _players.find(clientId);
        return (it != _players.end()) ? &it->second : nullptr;
    }

    uint32_t RTypeServer::getTotalScore() const {
        uint32_t total = 0;
        for (const auto& [clientId, player] : _players) total += player.score;
        return total;
    }

    uint8_t RTypeServer::getAlivePlayerCount() const {
        uint8_t count = 0;
        for (const auto& [clientId, player] : _players) {
            if (findEntityByNetworkId(player.networkId) != SIZE_MAX) count++;
        }
        return count;
    }

    void RTypeServer::broadcastEntitySpawn(uint32_t netId, network::payload::EntityType type,
                                           float x, float y, float vx, float vy, int32_t health) {
        auto packet = network::PacketBuilder::entitySpawn(netId, type, x, y, vx, vy, health);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastEntityDestroy(uint32_t netId) {
        auto packet = network::PacketBuilder::entityDestroy(netId);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastEntityPosition(uint32_t netId, float x, float y, float vx, float vy) {
        auto packet = network::PacketBuilder::entityPosition(netId, x, y, vx, vy);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastEntityHealth(uint32_t netId, int32_t current, int32_t max) {
        auto packet = network::PacketBuilder::entityHealth(netId, current, max);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastScoreUpdate(uint32_t playerNetId, uint32_t score) {
        auto packet = network::PacketBuilder::scoreUpdate(playerNetId, score);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastGameStart() {
        auto packet = network::PacketBuilder::gameStart(_levelId, config::MAX_PLAYERS,
                                                        _connectedPlayers, _seed);
        _network->broadcast(packet);
    }

    void RTypeServer::broadcastGameEnd(bool victory) {
        auto packet = network::PacketBuilder::gameEnd(victory, getTotalScore(),
                                                      static_cast<uint32_t>(_gameTime));
        _network->broadcast(packet);
    }

    void RTypeServer::syncAllPositions() {
        auto& positions = _registry.get_components<ecs::component::Position>();
        auto& velocities = _registry.get_components<ecs::component::Velocity>();

        for (const auto& [netId, entity] : _networkToEntity) {
            if (entity >= positions.size() || !positions[entity].has_value()) continue;

            float vx = 0, vy = 0;
            if (entity < velocities.size() && velocities[entity].has_value()) {
                vx = velocities[entity]->x;
                vy = velocities[entity]->y;
            }
            broadcastEntityPosition(netId, positions[entity]->x, positions[entity]->y, vx, vy);
        }
    }

    void RTypeServer::sendGameStateToClient(network::ClientId clientId) {
        auto& positions = _registry.get_components<ecs::component::Position>();
        auto& velocities = _registry.get_components<ecs::component::Velocity>();
        auto& healths = _registry.get_components<ecs::component::Health>();

        for (const auto& [netId, entity] : _networkToEntity) {
            if (entity >= positions.size() || !positions[entity].has_value()) continue;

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

            auto packet = network::PacketBuilder::entitySpawn(
                netId, type, positions[entity]->x, positions[entity]->y, vx, vy, health
            );
            _network->send(clientId, packet);
        }

        for (const auto& [cid, player] : _players) {
            auto packet = network::PacketBuilder::scoreUpdate(player.networkId, player.score);
            _network->send(clientId, packet);
        }
    }

    size_t RTypeServer::findEntityByNetworkId(uint32_t networkId) const {
        auto it = _networkToEntity.find(networkId);
        return (it != _networkToEntity.end()) ? it->second : SIZE_MAX;
    }

    uint32_t RTypeServer::getScoreForEnemy(network::payload::EntityType type) {
        using ET = network::payload::EntityType;
        switch (type) {
            case ET::ENEMY_BASIC: return config::SCORE_ENEMY_BASIC;
            case ET::ENEMY_FAST: return config::SCORE_ENEMY_FAST;
            case ET::ENEMY_TANK: return config::SCORE_ENEMY_TANK;
            case ET::ENEMY_SHOOTER: return config::SCORE_ENEMY_SHOOTER;
            case ET::ENEMY_BOSS: return config::SCORE_ENEMY_BOSS;
            default: return 0;
        }
    }

}