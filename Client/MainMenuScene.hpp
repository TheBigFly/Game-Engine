#ifndef MAINMENUSCENE_HPP
#define MAINMENUSCENE_HPP

#include "AScene.hpp"
#include "SceneManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "../Systems/Sys_ButtonInteraction.hpp"
#include "../Systems/Sys_DrawSprite.hpp"
#include "../Systems/Sys_DrawText.hpp"
#include <memory>
#include <map>
#include <string>

namespace ecs {
namespace scene {

class MainMenuScene : public AScene {
public:
    MainMenuScene(graphical_rtype::GraphicalLibrary& _graphical,
                  LobbyClient& lobby,
                  network::INetworkFactory& factory,
                  const std::string& host);
    ~MainMenuScene() override = default;

    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render() override;

private:
    void onCreateLobbyClicked();
    void onJoinLobbyClicked();
    void onRefreshListClicked();

    bool wasKeyJustPressed(int key);

    size_t createTextEntity(const std::string& text, float x, float y, float scale = 1.0f);
    size_t createButtonEntity(const std::string& text, float x, float y,
                               int buttonId, float width = 300.0f, float height = 50.0f,
                               float scale = 1.0f);
    size_t createSpriteEntity(const std::string& texturePath, float x, float y,
                               int width, int height, int rect_h, int rect_w,
                               int left_corner_w, int left_corner_h, float scale = 1.0f);

    graphical_rtype::GraphicalLibrary& _graphical;
    LobbyClient& _lobby;
    network::INetworkFactory& _factory;
    std::string _host;

    std::unique_ptr<ecs::system::ButtonInteraction> _buttonSystem;
    std::unique_ptr<ecs::system::DrawSprite> _drawSpriteSystem;
    std::unique_ptr<ecs::system::TextRenderer> _drawTextSystem;

    size_t _titleEntity;
    size_t _createButtonEntity;
    size_t _joinButtonEntity;
    size_t _refreshButtonEntity;
    size_t _instructionEntity;
    size_t _sprite1Entity;
    size_t _sprite2Entity;

    bool _entitiesCreated = false;
    std::map<int, bool> _previousKeyState;
    bool _requestCreateLobby = false;
    bool _requestLobbyClicked = false;
};

}
}

#endif // MAINMENUSCENE_HPP