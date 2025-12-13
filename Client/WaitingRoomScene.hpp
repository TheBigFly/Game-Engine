#ifndef WAITINGROOMSCENE_HPP
#define WAITINGROOMSCENE_HPP

#include "AScene.hpp"
#include "SceneManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Systems/Sys_DrawText.hpp"
#include <map>

namespace ecs {
namespace scene {

class WaitingRoomScene : public AScene {
public:
    WaitingRoomScene(graphical_rtype::GraphicalLibrary& _graphical, LobbyClient& lobby);
    ~WaitingRoomScene() override = default;

    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render() override;

private:
    bool wasKeyJustPressed(int key);
    void updatePlayerList();
    size_t createTextEntity(const std::string& text, float x, float y, float scale = 1.0f);

    graphical_rtype::GraphicalLibrary& _graphical;
    LobbyClient& _lobby;

    std::unique_ptr<ecs::system::DrawText> _drawTextSystem;
    std::map<int, bool> _previousKeyState;

    bool _entitiesCreated = false;
    bool _shouldStartGame = false;

    size_t _titleEntity;
    size_t _lobbyIdEntity;
    size_t _playersLabelEntity;
    size_t _player1Entity;
    size_t _player2Entity;
    size_t _player3Entity;
    size_t _player4Entity;
    size_t _instructionEntity;
    size_t _backInstructionEntity;
};

}
}

#endif // WAITINGROOMSCENE_HPP
