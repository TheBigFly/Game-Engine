#ifndef CREATELOBBYSCENE_HPP
#define CREATELOBBYSCENE_HPP

#include "AScene.hpp"
#include "SceneManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "../Systems/Sys_DrawText.hpp"
#include <string>
#include <map>

namespace ecs {
namespace scene {

class CreateLobbyScene : public AScene {
public:
    CreateLobbyScene(graphical_rtype::GraphicalLibrary& _graphical,
                     LobbyClient& lobby,
                     network::INetworkFactory& factory,
                     const std::string& host);
    ~CreateLobbyScene() override = default;

    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render() override;

private:
    bool wasKeyJustPressed(int key);
    void handleTextInput();
    size_t createTextEntity(const std::string& text, float x, float y, float scale = 1.0f);

    graphical_rtype::GraphicalLibrary& _graphical;
    LobbyClient& _lobby;
    network::INetworkFactory& _factory;
    std::string _host;

    std::unique_ptr<ecs::system::TextRenderer> _drawTextSystem;

    std::string _textInput;
    std::string _playerName;
    std::map<int, bool> _previousKeyState;
    bool _isTyping = true;
    bool _entitiesCreated = false;

    size_t _titleEntity;
    size_t _promptEntity;
    size_t _inputEntity;
    size_t _instructionEntity;
    size_t _backInstructionEntity;
    bool _lobbyjoin = false;
};

}
}

#endif // CREATELOBBYSCENE_HPP
