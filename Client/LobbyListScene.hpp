#ifndef LOBBYLISTSCENE_HPP
#define LOBBYLISTSCENE_HPP

#include "AScene.hpp"
#include "SceneManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include "../Network/Interface/INetworkFactory.hpp"
#include "../Systems/Sys_DrawText.hpp"
#include "../Systems/Sys_ButtonInteraction.hpp"
#include <map>
#include <vector>

namespace ecs {
namespace scene {

class LobbyListScene : public AScene {
public:
    LobbyListScene(graphical_rtype::GraphicalLibrary& _graphical,
                   LobbyClient& lobby,
                   network::INetworkFactory& factory,
                   const std::string& host);
    ~LobbyListScene() override = default;

    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render() override;

private:
    void refreshLobbyList();
    void onLobbyClicked(uint8_t lobbyId);
    void onLobbyJoined(const network::lobby::LobbyData& lobbyInfo);
    bool wasKeyJustPressed(int key);
    size_t createTextEntity(const std::string& text, float x, float y, float scale = 1.0f);
    size_t createButtonEntity(const std::string& text, float x, float y,
                               int buttonId, float width = 400.0f, float height = 100.0f,
                               float scale = 1.0f);

    graphical_rtype::GraphicalLibrary& _graphical;
    LobbyClient& _lobby;
    network::INetworkFactory& _factory;
    std::string _host;

    std::unique_ptr<ecs::system::TextRenderer> _drawTextSystem;
    std::unique_ptr<ecs::system::ButtonInteraction> _buttonSystem;

    std::map<int, bool> _previousKeyState;
    std::map<int, uint8_t> _buttonToLobbyId;

    bool _entitiesCreated = false;

    size_t _titleEntity;
    size_t _instructionEntity;
    size_t _backInstructionEntity;
    std::vector<size_t> _lobbyEntities;
    bool _requestWatingRoom = false;
};

}
}

#endif // LOBBYLISTSCENE_HPP