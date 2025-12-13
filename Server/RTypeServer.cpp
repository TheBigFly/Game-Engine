#include "RTypeServer.hpp"
#include "../Ecs/Systems/Sys_Movement.hpp"

namespace rtype {

    RTypeServer::RTypeServer(network::INetworkFactory& factory)
        : _waveManager(0)
    {
        _network = factory.createServer();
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
}