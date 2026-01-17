/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** BombermanGameScene - Implementation
*/

#include "BombermanGameScene.hpp"
#include "../../Lib/Ecs/Components/Comp_DeltaTime.hpp"
#include "../../Lib/Ecs/Components/Comp_Destructible.hpp"
#include "../../Lib/Ecs/Components/Comp_Health.hpp"
#include "../../Lib/Ecs/Components/Comp_NetworkId.hpp"
#include "../../Lib/Ecs/Components/Comp_BombermanEntityType.hpp"
#include "GameResultScene.hpp"
#include "MainMenuScene.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace bomberman {
namespace scene {

namespace Key = graphical_rtype::Key;

BombermanGameScene::BombermanGameScene(graphical_rtype::GraphicalLibrary &graphical,
                                       LobbyClient &lobby, InputManager &inputManager,
                                       network::INetworkFactory &factory, const std::string &host,
                                       uint16_t port, const std::string &playerName)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _port(port), _playerName(playerName) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey('W');
    _inputManager.trackKey('A');
    _inputManager.trackKey('S');
    _inputManager.trackKey('D');
    _inputManager.trackKey(Key::Space);
    _inputManager.trackKey(Key::Up);
    _inputManager.trackKey(Key::Left);
    _inputManager.trackKey(Key::Down);
    _inputManager.trackKey(Key::Right);
    _inputManager.trackKey(Key::LShift);
    _inputManager.trackKey(Key::RShift);

    _gameClient = std::make_unique<BombermanGameClient>();
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
    _sound_System = std::make_unique<ecs::system::Sound>(_graphical);

}

void BombermanGameScene::onEnter(Registry &registry) {
    _gameClient->onMapInit([this](uint8_t w, uint8_t h, const network::bomberman::MapInit &m) {
        onMapInit(w, h, m);
    });

    _gameClient->onPlayerState([this](const network::bomberman::PlayerState &s) {
        onPlayerState(s);
    });

    _gameClient->onBombSpawn([this](const network::bomberman::BombSpawn &s) {
        onBombSpawn(s);
    });

    _gameClient->onBombExplode([this](const network::bomberman::BombExplode &e) {
        onBombExplode(e);
    });

    _gameClient->onPlayerHit([this](uint8_t pid, uint8_t lives) {
        onPlayerHit(pid, lives);
    });

    _gameClient->onPlayerEliminated([this](uint8_t pid) {
        onPlayerEliminated(pid);
    });

    _gameClient->onWallDestroyed([this](uint8_t x, uint8_t y, bool p) {
        onWallDestroyed(x, y, p);
    });

    _gameClient->onPowerupSpawn([this](uint8_t x, uint8_t y) {
        onPowerupSpawn(x, y);
    });

    _gameClient->onPowerupCollected([this](uint8_t pid, uint8_t bombs) {
        onPowerupCollected(pid, bombs);
    });

    _gameClient->onGameState([this](uint16_t time) {
        onGameState(time);
    });

    _gameClient->onGameEnd([this](uint8_t winner, bool timeout, bool draw) {
        onGameEnd(winner, timeout, draw);
    });

    _gameClient->setDisconnectCallback([this]() {
        onDisconnect();
    });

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
        std::cout << "[BombermanGameScene] Disconnected detected - showing result screen" << std::endl;
        _sceneManager->switchScene(std::make_unique<GameResultScene>(
            _graphical, _lobby, _inputManager, _factory, _host,
            GameResultType::Disconnected, 0));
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
    _currentInput.up = _inputManager.isKeyHeld('W') || _inputManager.isKeyHeld(Key::Up);
    _currentInput.down = _inputManager.isKeyHeld('S') || _inputManager.isKeyHeld(Key::Down);
    _currentInput.left = _inputManager.isKeyHeld('A') || _inputManager.isKeyHeld(Key::Left);
    _currentInput.right = _inputManager.isKeyHeld('D') || _inputManager.isKeyHeld(Key::Right);

    // Prioritize vertical over horizontal to prevent diagonal movement
    if (_currentInput.up || _currentInput.down) {
        _currentInput.left = false;
        _currentInput.right = false;
    }

    // Bomb press - client accumulates this until it's sent
    _currentInput.placeBomb = _inputManager.isKeyJustPressed(Key::Space);

    // Dash - hold Shift while moving to dash
    _currentInput.dash = _inputManager.isKeyHeld(Key::LShift) || _inputManager.isKeyHeld(Key::RShift);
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

    // Render all entities with Drawable component via DrawSprite system
    // (floor, walls, powerups, bombs, explosions, players - sorted by layer)
    auto &gameRegistry = _gameClient->getRegistry();
    _sound_System->tick_run(gameRegistry);
    _drawSpriteSystem->tick_run(gameRegistry);

    // Render HUD on top (text-based, not sprite)
    renderHUD();
}

void BombermanGameScene::renderHUD() {
    // Time centered at top
    uint16_t remainingTime = _gameClient->getRemainingTime();
    int minutes = remainingTime / 60;
    int seconds = remainingTime % 60;

    std::ostringstream timeStr;
    timeStr << minutes << ":" << std::setfill('0') << std::setw(2) << seconds;
    _graphical.drawText(timeStr.str(), 370, 8, 1.2f);

    auto &clientRegistry = _gameClient->getRegistry();
    auto &entityTypes = clientRegistry.get_components<ecs::component::BombermanEntityType>();
    auto &networkIds = clientRegistry.get_components<ecs::component::NetworkId>();
    auto &healths = clientRegistry.get_components<ecs::component::Health>();
    auto &destructibles = clientRegistry.get_components<ecs::component::Destructible>();

    const uint32_t playerColors[] = {COLOR_PLAYER_1, COLOR_PLAYER_2, COLOR_PLAYER_3, COLOR_PLAYER_4};

    // Struct to hold player HUD data
    struct PlayerHUDData {
        int lives = 0;
        bool isAlive = false;
        bool exists = false;
    };
    std::vector<PlayerHUDData> playerData(4);

    // Collect player data from entities (using EntityType to find players)
    for (size_t i = 0; i < entityTypes.size(); ++i) {
        if (!entityTypes[i].has_value())
            continue;
        if (entityTypes[i]->type != network::bomberman::EntityType::PLAYER)
            continue;
        if (i >= networkIds.size() || !networkIds[i].has_value())
            continue;

        uint8_t playerId = static_cast<uint8_t>(networkIds[i]->id);
        if (playerId >= 4)
            continue;

        playerData[playerId].exists = true;

        if (i < healths.size() && healths[i].has_value()) {
            playerData[playerId].lives = healths[i]->current;
        }

        if (i < destructibles.size() && destructibles[i].has_value()) {
            playerData[playerId].isAlive = destructibles[i]->isAlive;
        }
    }

    auto drawPlayerHUD = [&](const PlayerHUDData &data, uint8_t playerId, float x) {
        uint32_t color = playerColors[playerId % 4];
        uint8_t r = (color >> 24) & 0xFF;
        uint8_t g = (color >> 16) & 0xFF;
        uint8_t b = (color >> 8) & 0xFF;

        std::ostringstream playerStr;
        playerStr << "P" << (int)(playerId + 1) << ": ";

        if (data.exists) {
            for (int j = 0; j < data.lives; ++j) {
                playerStr << "* ";
            }
            if (!data.isAlive) {
                playerStr << "X";
            }
        } else {
            playerStr << "-";
        }

        _graphical.drawText(playerStr.str(), x, 10, 0.8f, r, g, b);
    };

    // P3 and P4 to the LEFT of time
    drawPlayerHUD(playerData[2], 2, 20);   // P3
    drawPlayerHUD(playerData[3], 3, 130);  // P4

    // P1 and P2 to the RIGHT of time
    drawPlayerHUD(playerData[0], 0, 500);  // P1
    drawPlayerHUD(playerData[1], 1, 610);  // P2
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

void BombermanGameScene::onPlayerState(const network::bomberman::PlayerState &state) {
}

void BombermanGameScene::onBombSpawn(const network::bomberman::BombSpawn &spawn) {
}

void BombermanGameScene::onBombExplode(const network::bomberman::BombExplode &explode) {
}

void BombermanGameScene::onPlayerHit(uint8_t playerId, uint8_t remainingLives) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId << " hit! Lives: "
              << (int)remainingLives << std::endl;
}

void BombermanGameScene::onPlayerEliminated(uint8_t playerId) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId << " eliminated!" << std::endl;
}

void BombermanGameScene::onWallDestroyed(uint8_t gridX, uint8_t gridY, bool hasPowerup) {
}

void BombermanGameScene::onPowerupSpawn(uint8_t gridX, uint8_t gridY) {
}

void BombermanGameScene::onPowerupCollected(uint8_t playerId, uint8_t newMaxBombs) {
    std::cout << "[BombermanGameScene] Player " << (int)playerId << " collected powerup!"
              << std::endl;
}

void BombermanGameScene::onGameState(uint16_t remainingTime) {
}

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

} // namespace scene
} // namespace bomberman