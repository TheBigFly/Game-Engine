/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene
*/

#include "GameScene.hpp"
#include "MainMenuScene.hpp"
#include "../Ecs/Components/Comp_Position.hpp"
#include "../Ecs/Components/Comp_Drawable.hpp"
#include <iostream>

namespace ecs {
namespace scene {

namespace {
    constexpr int ESCAPE = 36;
    constexpr int W_KEY = 13;
    constexpr int A_KEY = 0;
    constexpr int S_KEY = 1;
    constexpr int D_KEY = 2;
    constexpr int SPACE = ' ';  // Use space character directly (ASCII 32)
    constexpr int UP = 126;
    constexpr int LEFT = 123;
    constexpr int DOWN = 125;
    constexpr int RIGHT = 124;
}

GameScene::GameScene(graphical_rtype::GraphicalLibrary& graphical,
                     network::INetworkFactory& factory,
                     const std::string& host,
                     uint16_t port,
                     const std::string& playerName)
    : _graphical(graphical)
    , _host(host)
    , _port(port)
    , _playerName(playerName)
{
    _registry = std::make_unique<Registry>();
    _registry->register_component<ecs::component::Position>();
    _registry->register_component<ecs::component::Drawable>();

    _gameClient = std::make_unique<GameClient>(factory);
    _drawSpriteSystem = std::make_unique<ecs::system::DrawSprite>(_graphical);
}

void GameScene::onEnter() {
    std::cout << "[GameScene] ========== ENTERING GAME SCENE ==========" << std::endl;
    std::cout << "[GameScene] Player name: " << _playerName << std::endl;
    std::cout << "[GameScene] Connecting to game server at " << _host << ":" << _port << std::endl;

    // Register callbacks
    _gameClient->onEntitySpawn([this](uint32_t entityId, network::payload::EntityType type, float x, float y) {
        onEntitySpawn(entityId, type, x, y);
    });

    _gameClient->onEntityDestroy([this](uint32_t entityId) {
        onEntityDestroy(entityId);
    });

    _gameClient->onScoreUpdate([this](uint32_t playerId, int32_t score) {
        onScoreUpdate(playerId, score);
    });

    _gameClient->onGameEnd([this](bool victory, int32_t finalScore) {
        onGameEnd(victory, finalScore);
    });

    // Connect to game server
    std::cout << "[GameScene] Attempting connection..." << std::endl;
    if (!_gameClient->connect(_host, _port)) {
        std::cerr << "[GameScene] !!!!! FAILED TO CONNECT TO GAME SERVER !!!!!" << std::endl;
        return;
    }

    std::cout << "[GameScene] ========== CONNECTED TO GAME SERVER! ==========" << std::endl;
}

void GameScene::onExit() {
    std::cout << "[GameScene] Exiting game scene" << std::endl;
    if (_gameClient) {
        _gameClient->disconnect();
    }
}

void GameScene::update(float deltaTime) {
    // Poll SFML events so window receives input
    _graphical.pollEvents();

    // Handle player input
    handleInput();

    // Send input to game client
    if (_gameClient) {
        _gameClient->setInput(_currentInput);
        _gameClient->update(deltaTime);
    }

    // Check for ESC to return to menu
    if (wasKeyJustPressed(ESCAPE)) {
        std::cout << "[GameScene] User pressed ESC, returning to main menu" << std::endl;
        // TODO: Need to properly transition back to main menu
        return;
    }

    // Display game end message
    if (_gameEnded) {
        std::cout << "[GameScene] Game ended. " << (_victory ? "VICTORY" : "DEFEAT")
                  << " - Score: " << _currentScore << std::endl;
    }
}

void GameScene::render() {
    if (!_graphical.isOpen()) {
        return;
    }

    _graphical.clearWindow();

    if (_gameClient && _drawSpriteSystem) {
        auto& registry = _gameClient->getRegistry();
        _drawSpriteSystem->tick_run(registry);
    }

    _graphical.display_game_window();
}

void GameScene::handleInput() {
    static bool debugPrinted = false;
    if (!debugPrinted) {
        std::cout << "[GameScene] SPACE constant value = " << SPACE << std::endl;
        debugPrinted = true;
    }

    bool w = _graphical.isBeingPressed(W_KEY);
    bool s = _graphical.isBeingPressed(S_KEY);
    bool a = _graphical.isBeingPressed(A_KEY);
    bool d = _graphical.isBeingPressed(D_KEY);

    static int debugCount = 0;
    if (debugCount++ % 60 == 0) {
        std::cout << "[GameScene] Calling isBeingPressed(" << SPACE << ") for SPACE" << std::endl;
    }

    bool space = _graphical.isBeingPressed(SPACE);
    bool up = _graphical.isBeingPressed(UP);
    bool down = _graphical.isBeingPressed(DOWN);
    bool left = _graphical.isBeingPressed(LEFT);
    bool right = _graphical.isBeingPressed(RIGHT);

    if (space) {
        std::cout << "[GameScene] SPACE key detected! (code=" << SPACE << ")" << std::endl;
    }

    _currentInput.up = w || up;
    _currentInput.down = s || down;
    _currentInput.left = a || left;
    _currentInput.right = d || right;
    _currentInput.shoot = space;

    if (_currentInput.shoot) {
        std::cout << "[GameScene] SHOOT input set to TRUE!" << std::endl;
    }
}

bool GameScene::wasKeyJustPressed(int key) {
    bool currentState = _graphical.isBeingPressed(key);
    bool previousState = _previousKeyState[key];
    _previousKeyState[key] = currentState;
    return currentState && !previousState;
}

void GameScene::onEntitySpawn(uint32_t entityId, network::payload::EntityType type, float x, float y) {
    std::cout << "[GameScene] Entity spawned: ID=" << entityId
              << " Type=" << static_cast<int>(type)
              << " Position=(" << x << ", " << y << ")" << std::endl;
}

void GameScene::onEntityDestroy(uint32_t entityId) {
    std::cout << "[GameScene] Entity destroyed: ID=" << entityId << std::endl;
}

void GameScene::onScoreUpdate(uint32_t playerId, int32_t score) {
    std::cout << "[GameScene] Score update: Player=" << playerId << " Score=" << score << std::endl;
    if (playerId == _gameClient->getMyClientId()) {
        _currentScore = score;
    }
}

void GameScene::onGameEnd(bool victory, int32_t finalScore) {
    std::cout << "[GameScene] Game ended! Victory=" << victory << " Final Score=" << finalScore << std::endl;
    _gameEnded = true;
    _victory = victory;
    _currentScore = finalScore;
}

}
}
