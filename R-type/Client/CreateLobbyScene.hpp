/*
** EPITECH PROJECT, 2025
** RType
** File description:
** CreateLobbyScene - Scene for creating a lobby with lobby name input
*/

#ifndef CREATELOBBYSCENE_HPP
#define CREATELOBBYSCENE_HPP

#include <string>

#include "Ecs/Systems/IScene.hpp"
// #include "../../Lib/Graphical/GraphicalLibrary.hpp"
// #include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"

namespace ecs {
namespace scene {

class CreateLobbyScene : public IScene {
  public:
    CreateLobbyScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                     InputManager &inputManager, network::INetworkFactory &factory,
                     const std::string &host);
    ~CreateLobbyScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleTextInput(Registry &registry);
    void updateInputDisplay(Registry &registry);

    graphical_rtype::IGraphicalLIbrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    SceneManager *_sceneManager = nullptr;

    std::string _textInput;
    std::string _lobbyName;
    bool _lobbyJoined = false;
    int _frameCount = 0;
    network::lobby::GameMode _selectedMode = network::lobby::GameMode::NORMAL;

    size_t _titleEntity = 0;
    size_t _promptEntity = 0;
    size_t _inputEntity = 0;
    size_t _instructionEntity = 0;
    size_t _backInstructionEntity = 0;
    size_t _modeEntity = 0;
    size_t _modeValueEntity = 0;
    size_t _soundEntity = 0;
};

} // namespace scene
} // namespace ecs

#endif // CREATELOBBYSCENE_HPP