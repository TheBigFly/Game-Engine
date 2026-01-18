#ifndef WAITINGROOMSCENE_HPP
#define WAITINGROOMSCENE_HPP

#include "Ecs/Systems/IScene.hpp"
// #include "../../Lib/Graphical/GraphicalLibrary.hpp"
// #include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"
#include <string>
#include <vector>

namespace ecs {
namespace scene {

class WaitingRoomScene : public IScene {
  public:
    WaitingRoomScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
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

    void handleChatInput(Registry &registry);
    void updateInputDisplay(Registry &registry);

    graphical_rtype::IGraphicalLIbrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    std::string _playerName;
    SceneManager *_sceneManager = nullptr;

    bool _shouldStartGame = false;
    bool _shouldReturnToMenu = false;
    uint16_t _gamePort = 0;
    uint8_t _gameLevelId = 1;

    size_t _titleEntity = 0;
    size_t _lobbyIdEntity = 0;
    size_t _gameModeEntity = 0;
    size_t _playersLabelEntity = 0;
    size_t _player1Entity = 0;
    size_t _player2Entity = 0;
    size_t _player3Entity = 0;
    size_t _player4Entity = 0;
    size_t _instructionEntity = 0;
    size_t _backInstructionEntity = 0;

    size_t _chatTextEntity = 0;
    std::vector<std::string> _chatHistory;

    bool _isTyping = false;
    std::string _chatInput;
    size_t _chatInputEntity = 0;
    int _frameCount = 0;
    size_t _soundEntity = 0;
};
} // namespace scene
} // namespace ecs

#endif // WAITINGROOMSCENE_HPP