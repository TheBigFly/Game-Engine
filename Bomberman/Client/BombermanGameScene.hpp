/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** BombermanGameScene - Main gameplay scene
*/

#ifndef BOMBERMAN_GAMESCENE_HPP_
#define BOMBERMAN_GAMESCENE_HPP_

#include "../../Lib/Ecs/Systems/IScene.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include "../../Lib/Network/Protocol/BombermanPayloads.hpp"
#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"
#include "BombermanGameClient.hpp"
#include "../../Lib/Ecs/Systems/Sys_DrawSprite.hpp"

#include <memory>
#include <string>
#include <vector>

namespace bomberman {
namespace scene {

class BombermanGameScene : public ecs::scene::IScene {
  public:
    BombermanGameScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                       InputManager &inputManager, network::INetworkFactory &factory,
                       const std::string &host, uint16_t port, const std::string &playerName);
    ~BombermanGameScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void render(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleInput();

    void onMapInit(uint8_t width, uint8_t height, const network::bomberman::MapInit &map);
    void onPlayerState(const network::bomberman::PlayerState &state);
    void onBombSpawn(const network::bomberman::BombSpawn &spawn);
    void onBombExplode(const network::bomberman::BombExplode &explode);
    void onPlayerHit(uint8_t playerId, uint8_t remainingLives);
    void onPlayerEliminated(uint8_t playerId);
    void onWallDestroyed(uint8_t gridX, uint8_t gridY, bool hasPowerup);
    void onPowerupSpawn(uint8_t gridX, uint8_t gridY);
    void onPowerupCollected(uint8_t playerId, uint8_t newMaxBombs);
    void onGameState(uint16_t remainingTime);
    void onGameEnd(uint8_t winnerId, bool isTimeout, bool isDraw);
    void onDisconnect();

    void renderGrid();
    void renderPlayers();
    void renderBombs();
    void renderExplosions();
    void renderPowerups();
    void renderHUD();

    float gridToPixelX(uint8_t gridX) const;
    float gridToPixelY(uint8_t gridY) const;

    graphical_rtype::GraphicalLibrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    uint16_t _port;
    std::string _playerName;
    SceneManager *_sceneManager = nullptr;

    std::unique_ptr<BombermanGameClient> _gameClient;
    std::unique_ptr<ecs::system::DrawSprite> _drawSpriteSystem;

    BombermanInputState _currentInput;
    bool _gameEnded = false;
    bool _disconnected = false;
    uint8_t _winnerId = 0;
    bool _isTimeoutWin = false;
    bool _isDraw = false;

    static constexpr float CELL_SIZE = 40.0f;
    static constexpr float HUD_HEIGHT = 40.0f;

    float getGridOffsetX() const;
    float getGridOffsetY() const;

    static constexpr uint32_t COLOR_FLOOR = 0x333333FF;
    static constexpr uint32_t COLOR_WALL_INDESTRUCTIBLE = 0x888888FF;
    static constexpr uint32_t COLOR_WALL_DESTRUCTIBLE = 0x8B4513FF;
    static constexpr uint32_t COLOR_BOMB = 0x000000FF;
    static constexpr uint32_t COLOR_EXPLOSION = 0xFF4500FF;
    static constexpr uint32_t COLOR_POWERUP = 0x9400D3FF;

    static constexpr uint32_t COLOR_PLAYER_1 = 0x0000FFFF;
    static constexpr uint32_t COLOR_PLAYER_2 = 0xFF0000FF;
    static constexpr uint32_t COLOR_PLAYER_3 = 0x00FF00FF;
    static constexpr uint32_t COLOR_PLAYER_4 = 0xFFFF00FF;
};

} // namespace scene
} // namespace bomberman

#endif /* !BOMBERMAN_GAMESCENE_HPP_ */
