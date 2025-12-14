/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameScene
*/

#include "GameScene.hpp"

namespace ecs {
namespace scene {

GameScene::GameScene(graphical_rtype::GraphicalLibrary& _graphical, LobbyClient& lobby)
    : _graphical(_graphical), _lobby(lobby) {

}

GameScene::~GameScene()
{
}


void GameScene::render()
{
    _graphical.clearWindow();
    _drawSpriteSystem->tick_run(*_registry);
    _drawTextSystem->tick_run(*_registry);
    _graphical.display_game_window();
}

}
}