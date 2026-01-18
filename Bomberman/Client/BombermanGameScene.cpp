/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** BombermanGameScene - Implementation
*/

#include "BombermanGameScene.hpp"
#include "Ecs/Components/Comp_BombermanEntityType.hpp"
#include "Ecs/Components/Comp_DeltaTime.hpp"
#include "Ecs/Components/Comp_Destructible.hpp"
#include "Ecs/Components/Comp_Drawable.hpp"
#include "Ecs/Components/Comp_Health.hpp"
#include "Ecs/Components/Comp_NetworkId.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "GameResultScene.hpp"
#include "Graphical/GameSettings.hpp"
#include "MainMenuScene.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace bomberman {
namespace scene {

namespace Key = graphical_rtype::Key;

BombermanGameScene::BombermanGameScene(graphical_rtype::IGraphicalLIbrary &graphical,
                                       LobbyClient &lobby, InputManager &inputManager,
                                       network::INetworkFactory &factory, const std::string &host,
                                       uint16_t port, const std::string &playerName)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _port(port), _playerName(playerName) {
    _inputManager.trackKey(Key::Escape);

    // Track keys from settings
    auto &settings = GameSettings::getInstance();
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_UP));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_DOWN));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_LEFT));
    _inputManager.trackKey(settings.getKey(GameAction::MOVE_RIGHT));
    _inputManager.trackKey(settings.getKey(GameAction::ACTION_PRIMARY));
    _inputManager.trackKey(settings.getKey(GameAction::ACTION_SECONDARY));

    _gameClient = std::make_unique<BombermanGameClient>();
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
    _sound_System = std::make_unique<ecs::system::Sound>(_graphical);
}

void BombermanGameScene::onEnter(Registry &registry) {
    _gameClient->onMapInit(
        [this](uint8_t w, uint8_t h, const network::bomberman::MapInit &m) { onMapInit(w, h, m); });

    _gameClient->onPlayerState(
        [this](const network::bomberman::PlayerState &s) { onPlayerState(s); });

    _gameClient->onBombSpawn([this](const network::bomberman::BombSpawn &s) { onBombSpawn(s); });

    _gameClient->onBombExplode([this](const network::bomberman::BombExplode &e, uint8_t ownerId) {
        onBombExplode(e, ownerId);
    });

    _gameClient->onPlayerHit([this](uint8_t pid, uint8_t lives) { onPlayerHit(pid, lives); });

    _gameClient->onPlayerEliminated([this](uint8_t pid) { onPlayerEliminated(pid); });

    _gameClient->onWallDestroyed(
        [this](uint8_t x, uint8_t y, bool p) { onWallDestroyed(x, y, p); });

    _gameClient->onPowerupSpawn([this](uint8_t x, uint8_t y) { onPowerupSpawn(x, y); });

    _gameClient->onPowerupCollected(
        [this](uint8_t pid, uint8_t bombs) { onPowerupCollected(pid, bombs); });

    _gameClient->onGameState([this](uint16_t time) { onGameState(time); });

    _gameClient->onGameEnd(
        [this](uint8_t winner, bool timeout, bool draw) { onGameEnd(winner, timeout, draw); });

    _gameClient->setDisconnectCallback([this]() { onDisconnect(); });
    _graphical.play_music("Bomberman/Client/Assets/sounds/Bomber_theme.ogg");
    std::cout << "[BombermanGameScene] Connecting to game server at " << _host << ":" << _port
              << std::endl;
    if (!_gameClient->connect(_host, _port)) {
        std::cerr << "[BombermanGameScene] Failed to connect to game server" << std::endl;
        return;
    }
    std::cout << "[BombermanGameScene] Connected to game server!" << std::endl;
}

void BombermanGameScene::onExit(Registry &registry) {
    if (_gameClient) {
        _graphical.stop_music();
        _gameClient->disconnect();
    }
}

void BombermanGameScene::tick_run(Registry &registry) {
    float deltaTime = 0.0f;
    auto &dtComponents = registry.get_components<ecs::component::DeltaTime>();
    if (dtComponents.size() > 0 && dtComponents[0].has_value()) {
        deltaTime = dtComponents[0]->value;
    }

    handleInput();

    if (_gameClient) {
        _gameClient->setInput(_currentInput);
        _gameClient->update(deltaTime);
    }

    updateFlash(deltaTime);

    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        const auto *lobby = _lobby.getCurrentLobby();
        if (lobby) {
            _lobby.leaveLobby(lobby->id);
        }
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    if (_disconnected) {
        std::cout << "[BombermanGameScene] Disconnected detected - showing result screen"
                  << std::endl;
        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host, GameResultType::Disconnected, 0));
        return;
    }

    if (_gameEnded) {
        std::cout << "[BombermanGameScene] Game ended - Winner: " << (int)_winnerId
                  << " (timeout: " << _isTimeoutWin << ", draw: " << _isDraw << ")" << std::endl;

        GameResultType resultType;
        if (_isDraw) {
            resultType = GameResultType::Draw;
        } else if (_winnerId == _gameClient->getMyPlayerId()) {
            resultType = GameResultType::Victory;
        } else {
            resultType = GameResultType::Defeat;
        }

        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host, resultType, _winnerId));
        return;
    }
}

void BombermanGameScene::handleInput() {
    auto &settings = GameSettings::getInstance();

    int keyUp = settings.getKey(GameAction::MOVE_UP);
    int keyDown = settings.getKey(GameAction::MOVE_DOWN);
    int keyLeft = settings.getKey(GameAction::MOVE_LEFT);
    int keyRight = settings.getKey(GameAction::MOVE_RIGHT);
    int keyAction = settings.getKey(GameAction::ACTION_PRIMARY);
    int keySpecial = settings.getKey(GameAction::ACTION_SECONDARY);

    _currentInput.up = _inputManager.isKeyHeld(keyUp);
    _currentInput.down = _inputManager.isKeyHeld(keyDown);
    _currentInput.left = _inputManager.isKeyHeld(keyLeft);
    _currentInput.right = _inputManager.isKeyHeld(keyRight);

    // Prioritize vertical over horizontal to prevent diagonal movement
    if (_currentInput.up || _currentInput.down) {
        _currentInput.left = false;
        _currentInput.right = false;
    }

    _currentInput.placeBomb = _inputManager.isKeyJustPressed(keyAction);
    _currentInput.dash = _inputManager.isKeyHeld(keySpecial);
}

void BombermanGameScene::render(Registry &registry) {
    if (!_gameClient) {
        _graphical.drawText("No game client...", 300, 280, 1.0f);
        return;
    }
    if (!_gameClient->isMapInitialized()) {
        std::string status = "Waiting for map... (connected: " +
                             std::string(_gameClient->isConnected() ? "yes" : "no") +
                             ", playerId: " + std::to_string(_gameClient->getMyPlayerId()) + ")";
        _graphical.drawText(status, 100, 280, 0.8f);
        return;
    }

    auto &gameRegistry = _gameClient->getRegistry();
    _sound_System->tick_run(gameRegistry);
    _drawSpriteSystem->tick_run(gameRegistry);
    renderHUD();
}

void BombermanGameScene::createHudEntities() {
    if (_hudEntitiesCreated || !_gameClient || !_gameClient->isMapInitialized())
        return;

    auto &registry = _gameClient->getRegistry();

    _hudBackgroundEntity = registry.spawn_entity();
    ecs::component::Drawable bgDrawable =
        _drawableGenerator.Generate_HudBackground(800, static_cast<int>(HUD_HEIGHT));
    registry.add_component<ecs::component::Drawable>(_hudBackgroundEntity, std::move(bgDrawable));
    registry.add_component<ecs::component::Position>(_hudBackgroundEntity,
                                                     ecs::component::Position{0.0f, 0.0f});

    const float playerXPositions[4] = {10.0f, 140.0f, 520.0f, 660.0f};

    for (uint8_t playerId = 0; playerId < 4; ++playerId) {
        PlayerHudEntities &hudEntities = _playerHudEntities[playerId];
        float baseX = playerXPositions[playerId];
        float baseY = 4.0f;

        hudEntities.iconEntity = registry.spawn_entity();
        ecs::component::Drawable iconDrawable;
        switch (playerId) {
            case 0:
                iconDrawable =
                    _drawableGenerator.Generate_IconPlayer1(static_cast<int>(HUD_ICON_SIZE));
                break;
            case 1:
                iconDrawable =
                    _drawableGenerator.Generate_IconPlayer2(static_cast<int>(HUD_ICON_SIZE));
                break;
            case 2:
                iconDrawable =
                    _drawableGenerator.Generate_IconPlayer3(static_cast<int>(HUD_ICON_SIZE));
                break;
            case 3:
                iconDrawable =
                    _drawableGenerator.Generate_IconPlayer4(static_cast<int>(HUD_ICON_SIZE));
                break;
        }
        registry.add_component<ecs::component::Drawable>(hudEntities.iconEntity,
                                                         std::move(iconDrawable));
        registry.add_component<ecs::component::Position>(hudEntities.iconEntity,
                                                         ecs::component::Position{baseX, baseY});

        for (int i = 0; i < 3; ++i) {
            size_t heartEntity = registry.spawn_entity();
            ecs::component::Drawable heartDrawable =
                _drawableGenerator.Generate_heart(static_cast<int>(HUD_HEART_SIZE));
            registry.add_component<ecs::component::Drawable>(heartEntity, std::move(heartDrawable));
            float heartX = baseX + HUD_ICON_SIZE + 4.0f + i * (HUD_HEART_SIZE + 2.0f);
            registry.add_component<ecs::component::Position>(
                heartEntity, ecs::component::Position{heartX, baseY + 2.0f});
            hudEntities.heartEntities.push_back(heartEntity);
        }
    }

    _hudEntitiesCreated = true;
}

void BombermanGameScene::updateHudEntities() {
    if (!_hudEntitiesCreated || !_gameClient)
        return;

    auto &registry = _gameClient->getRegistry();
    auto &drawables = registry.get_components<ecs::component::Drawable>();
    auto &positions = registry.get_components<ecs::component::Position>();

    const float playerXPositions[4] = {10.0f, 140.0f, 520.0f, 660.0f};

    for (uint8_t playerId = 0; playerId < 4; ++playerId) {
        PlayerHudEntities &hudEntities = _playerHudEntities[playerId];
        const PlayerHudData *hudData = _gameClient->getPlayerHudDataFor(playerId);

        uint8_t lives = hudData ? hudData->lives : 0;
        bool isAlive = hudData ? hudData->isAlive : false;

        for (size_t i = 0; i < hudEntities.heartEntities.size(); ++i) {
            size_t heartEntity = hudEntities.heartEntities[i];
            if (heartEntity < drawables.size() && drawables[heartEntity].has_value()) {
                if (i < lives && isAlive) {
                    drawables[heartEntity]->layer = 100; // Visible
                } else {
                    drawables[heartEntity]->layer = -1; // Hidden
                }
            }
        }

        if (hudData) {
            float baseX = playerXPositions[playerId];
            float rowSpacing = HUD_POWERUP_SIZE + 2.0f;
            float bombY = HUD_ICON_SIZE + 4.0f;
            float rangeY = bombY + rowSpacing;
            float dashY = rangeY + rowSpacing;

            while (hudEntities.bombPowerupEntities.size() < hudData->bombPowerupsCollected) {
                size_t entity = registry.spawn_entity();
                ecs::component::Drawable drawable =
                    _drawableGenerator.Generate_HudPowerupBomb(static_cast<int>(HUD_POWERUP_SIZE));
                registry.add_component<ecs::component::Drawable>(entity, std::move(drawable));
                registry.add_component<ecs::component::Position>(
                    entity, ecs::component::Position{baseX, bombY});
                hudEntities.bombPowerupEntities.push_back(entity);
            }
            for (size_t i = 0; i < hudEntities.bombPowerupEntities.size(); ++i) {
                size_t entity = hudEntities.bombPowerupEntities[i];
                if (entity < positions.size() && positions[entity].has_value()) {
                    positions[entity]->x = baseX + i * (HUD_POWERUP_SIZE + 1.0f);
                    positions[entity]->y = bombY;
                }
            }

            while (hudEntities.rangePowerupEntities.size() < hudData->rangePowerupsCollected) {
                size_t entity = registry.spawn_entity();
                ecs::component::Drawable drawable =
                    _drawableGenerator.Generate_HudPowerupFlame(static_cast<int>(HUD_POWERUP_SIZE));
                registry.add_component<ecs::component::Drawable>(entity, std::move(drawable));
                registry.add_component<ecs::component::Position>(
                    entity, ecs::component::Position{baseX, rangeY});
                hudEntities.rangePowerupEntities.push_back(entity);
            }
            for (size_t i = 0; i < hudEntities.rangePowerupEntities.size(); ++i) {
                size_t entity = hudEntities.rangePowerupEntities[i];
                if (entity < positions.size() && positions[entity].has_value()) {
                    positions[entity]->x = baseX + i * (HUD_POWERUP_SIZE + 1.0f);
                    positions[entity]->y = rangeY;
                }
            }

            while (hudEntities.dashPowerupEntities.size() < hudData->dashPowerupsCollected) {
                size_t entity = registry.spawn_entity();
                ecs::component::Drawable drawable =
                    _drawableGenerator.Generate_HudPowerupSpeed(static_cast<int>(HUD_POWERUP_SIZE));
                registry.add_component<ecs::component::Drawable>(entity, std::move(drawable));
                registry.add_component<ecs::component::Position>(
                    entity, ecs::component::Position{baseX, dashY});
                hudEntities.dashPowerupEntities.push_back(entity);
            }
            for (size_t i = 0; i < hudEntities.dashPowerupEntities.size(); ++i) {
                size_t entity = hudEntities.dashPowerupEntities[i];
                if (entity < positions.size() && positions[entity].has_value()) {
                    positions[entity]->x = baseX + i * (HUD_POWERUP_SIZE + 1.0f);
                    positions[entity]->y = dashY;
                }
            }
        }
    }
}

void BombermanGameScene::renderHUD() {
    createHudEntities();
    updateHudEntities();

    uint16_t remainingTime = _gameClient->getRemainingTime();
    int minutes = remainingTime / 60;
    int seconds = remainingTime % 60;

    std::ostringstream timeStr;
    timeStr << minutes << ":" << std::setfill('0') << std::setw(2) << seconds;
    _graphical.drawText(timeStr.str(), 370, 8, 1.2f, 255, 255, 255);
}

float BombermanGameScene::getGridOffsetX() const {
    if (!_gameClient || !_gameClient->isMapInitialized())
        return 0.0f;
    const auto &map = _gameClient->getMap();
    float mapWidth = map.width * CELL_SIZE;
    return (800.0f - mapWidth) / 2.0f;
}

float BombermanGameScene::getGridOffsetY() const {
    if (!_gameClient || !_gameClient->isMapInitialized())
        return HUD_HEIGHT;
    const auto &map = _gameClient->getMap();
    float mapHeight = map.height * CELL_SIZE;
    return HUD_HEIGHT + (600.0f - HUD_HEIGHT - mapHeight) / 2.0f;
}

void BombermanGameScene::onMapInit(uint8_t width, uint8_t height,
                                   const network::bomberman::MapInit &map) {
    std::cout << "[BombermanGameScene] Map initialized: " << (int)width << "x" << (int)height
              << std::endl;
}

void BombermanGameScene::onPlayerState(const network::bomberman::PlayerState &state) {}

void BombermanGameScene::onBombSpawn(const network::bomberman::BombSpawn &spawn) {}

void BombermanGameScene::onBombExplode(const network::bomberman::BombExplode &explode,
                                       uint8_t ownerId) {
    if (_gameClient && ownerId == _gameClient->getMyPlayerId()) {
        triggerFlash(FlashType::Orange);
    }
}

void BombermanGameScene::onPlayerHit(uint8_t playerId, uint8_t remainingLives) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId
              << " hit! Lives: " << (int)remainingLives << std::endl;

    if (_gameClient && playerId == _gameClient->getMyPlayerId()) {
        triggerFlash(FlashType::Red);
    }
}

void BombermanGameScene::onPlayerEliminated(uint8_t playerId) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId << " eliminated!" << std::endl;
}

void BombermanGameScene::onWallDestroyed(uint8_t gridX, uint8_t gridY, bool hasPowerup) {}

void BombermanGameScene::onPowerupSpawn(uint8_t gridX, uint8_t gridY) {}

void BombermanGameScene::onPowerupCollected(uint8_t playerId, uint8_t newMaxBombs) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId << " collected powerup!"
              << std::endl;
}

void BombermanGameScene::onGameState(uint16_t remainingTime) {}

void BombermanGameScene::onGameEnd(uint8_t winnerId, bool isTimeout, bool isDraw) {
    _gameEnded = true;
    _winnerId = winnerId;
    _isTimeoutWin = isTimeout;
    _isDraw = isDraw;

    if (isDraw) {
        std::cout << "[BombermanGameScene] Game ended in a DRAW!" << std::endl;
    } else {
        std::cout << "[BombermanGameScene] Game ended! Winner: Player " << (int)winnerId
                  << std::endl;
    }
}

void BombermanGameScene::onDisconnect() {
    std::cout << "[BombermanGameScene] onDisconnect callback triggered!" << std::endl;
    _disconnected = true;
}

void BombermanGameScene::triggerFlash(FlashType type) {
    if (!_gameClient || !_gameClient->isMapInitialized())
        return;

    auto &registry = _gameClient->getRegistry();

    if (_flashEntity != SIZE_MAX) {
        registry.kill_entity(_flashEntity);
        _flashEntity = SIZE_MAX;
    }

    _flashEntity = registry.spawn_entity();

    ecs::component::Drawable flashDrawable;
    if (type == FlashType::Orange) {
        flashDrawable = _drawableGenerator.Generate_FlashOrange(800, 600);
    } else if (type == FlashType::Red) {
        flashDrawable = _drawableGenerator.Generate_FlashRed(800, 600);
    }

    registry.add_component<ecs::component::Drawable>(_flashEntity, std::move(flashDrawable));
    registry.add_component<ecs::component::Position>(_flashEntity,
                                                     ecs::component::Position{0.0f, 0.0f});

    _currentFlash = type;
    _flashTimer = FLASH_DURATION;
}

void BombermanGameScene::updateFlash(float deltaTime) {
    if (_currentFlash == FlashType::None || _flashEntity == SIZE_MAX)
        return;

    _flashTimer -= deltaTime;

    if (_flashTimer <= 0.0f) {
        if (_gameClient && _flashEntity != SIZE_MAX) {
            _gameClient->getRegistry().kill_entity(_flashEntity);
            _flashEntity = SIZE_MAX;
        }
        _currentFlash = FlashType::None;
        _flashTimer = 0.0f;
    }
}

} // namespace scene
} // namespace bomberman