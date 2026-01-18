/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ChangeNameScene - Scene to change player name
*/

#ifndef CHANGENAMECSENE_HPP
#define CHANGENAMECSENE_HPP

#include "../../Lib/Ecs/Systems/IScene.hpp"
//#include "../../Lib/Graphical/GraphicalLibrary.hpp"
//#include "../../Lib/Graphical/IGraphicalLIbrary.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"
#include <string>

namespace ecs {
namespace scene {

class ChangeNameScene : public IScene {
  public:
    ChangeNameScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                    InputManager &inputManager, network::INetworkFactory &factory,
                    const std::string &host, const std::string &currentName = "");
    ~ChangeNameScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

    std::string getPlayerName() const { return _playerName; }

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
    std::string _playerName;
    int _frameCount = 0;

    size_t _titleEntity = 0;
    size_t _promptEntity = 0;
    size_t _inputEntity = 0;
    size_t _instructionEntity = 0;
    size_t _backInstructionEntity = 0;
};

} // namespace scene
} // namespace ecs

#endif // CHANGENAMECSENE_HPP
