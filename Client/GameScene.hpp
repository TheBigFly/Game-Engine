/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene
*/

#ifndef GAMESCENE_HPP_
#define GAMESCENE_HPP_

#include "AScene.hpp"
#include "SceneManager.hpp"
#include "GameClient.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include "../Ecs/Systems/Sys_DrawSprite.hpp"
#include "../Network/Asio/AsioNetworkFactory.hpp"
#include <map>
#include <memory>
#include <string>

namespace ecs {
namespace scene {

class GameScene : public AScene {
public:
    GameScene(graphical_rtype::GraphicalLibrary& graphical,
              network::INetworkFactory& factory,
              const std::string& host,
              uint16_t port,
              const std::string& playerName);

    ~GameScene() override = default;

    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render() override;

private:
    void handleInput();
    bool wasKeyJustPressed(int key);

    // GameClient event callbacks
    void onEntitySpawn(uint32_t entityId, network::payload::EntityType type, float x, float y);
    void onEntityDestroy(uint32_t entityId);
    void onScoreUpdate(uint32_t playerId, int32_t score);
    void onGameEnd(bool victory, int32_t finalScore);

    graphical_rtype::GraphicalLibrary& _graphical;
    std::string _host;
    uint16_t _port;
    std::string _playerName;

    std::unique_ptr<GameClient> _gameClient;
    std::unique_ptr<ecs::system::DrawSprite> _drawSpriteSystem;

    InputState _currentInput;
    std::map<int, bool> _previousKeyState;

    int32_t _currentScore = 0;
    bool _gameEnded = false;
    bool _victory = false;
};

}
}

#endif /* !GAMESCENE_HPP_ */
