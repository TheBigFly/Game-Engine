/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** WaitingRoomScene - Lobby waiting room before game starts
*/

#ifndef BOMBERMAN_WAITINGROOMSCENE_HPP_
#define BOMBERMAN_WAITINGROOMSCENE_HPP_

#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"
#include "../../Lib/Ecs/Systems/IScene.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"

#include <string>
#include <vector>

namespace bomberman {
namespace scene {

class WaitingRoomScene : public ecs::scene::IScene {
  public:
    WaitingRoomScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                     InputManager &inputManager, network::INetworkFactory &factory,
                     const std::string &host, const std::string &playerName);
    ~WaitingRoomScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void updatePlayerList(Registry &registry);
    void updateChatDisplay(Registry &registry);
    void updateInputDisplay(Registry &registry);
    void handleChatInput(Registry &registry);

    graphical_rtype::GraphicalLibrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    std::string _playerName;
    SceneManager *_sceneManager = nullptr;

    size_t _titleEntity = 0;
    size_t _lobbyIdEntity = 0;
    size_t _playersLabelEntity = 0;
    size_t _player1Entity = 0;
    size_t _player2Entity = 0;
    size_t _player3Entity = 0;
    size_t _player4Entity = 0;
    size_t _instructionEntity = 0;
    size_t _backInstructionEntity = 0;
    size_t _chatTextEntity = 0;
    size_t _chatInputEntity = 0;

    bool _shouldStartGame = false;
    bool _shouldReturnToMenu = false;
    uint16_t _gamePort = 0;

    bool _isTyping = false;
    std::string _chatInput;
    std::vector<std::string> _chatHistory;
    int _frameCount = 0;
};

} // namespace scene
} // namespace bomberman

#endif /* !BOMBERMAN_WAITINGROOMSCENE_HPP_ */
