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
#include "LobbyClient.hpp"
#include "GraphicalLibrary.hpp"
#include "Sys_DrawText.hpp"
#include "Sys_DrawSprite.hpp"
#include "Sys_PlayerEvents.hpp"

namespace ecs {
namespace scene {

class GameScene : public AScene {
    public:
        GameScene(graphical_rtype::GraphicalLibrary& _graphical, LobbyClient& lobby);
        ~GameScene() override = default;
        void onEnter() override;
        void onExit() override;
        void update(float deltaTime) override;
        void render() override;

    protected:
    private:
        std::unique_ptr<ecs::system::DrawText> _drawTextSystem;
        std::unique_ptr<ecs::system::DrawSprite> _drawSpriteSystem;
        std::unique_ptr<ecs::system::Sys_PlayerEvents> _playerEvent;
        graphical_rtype::GraphicalLibrary& _graphical;
        LobbyClient& _lobby;
};

}
}

#endif /* !GAMESCENE_HPP_ */
