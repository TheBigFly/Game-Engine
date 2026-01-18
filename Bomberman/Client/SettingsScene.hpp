/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** SettingsScene - Settings menu for key mapping and accessibility
*/

#ifndef BOMBERMAN_SETTINGSSCENE_HPP
#define BOMBERMAN_SETTINGSSCENE_HPP

#include "Ecs/Systems/IScene.hpp"
#include "Graphical/GameSettings.hpp"
#include "InputManager.hpp"
#include "LobbyClient.hpp"
#include "Network/Interface/INetworkFactory.hpp"
#include "SceneManager.hpp"
#include <functional>
#include <string>

namespace bomberman {
namespace scene {

class SettingsScene : public ecs::scene::IScene {
  public:
    SettingsScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                  InputManager &inputManager, network::INetworkFactory &factory,
                  const std::string &host);
    ~SettingsScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void handleButtonClicks(Registry &registry);
    void handleKeyCapture(Registry &registry);
    void updateKeyDisplays(Registry &registry);
    void updateColorblindDisplay(Registry &registry);
    void showPressAKey(Registry &registry);
    int captureAnyKey();

    graphical_rtype::IGraphicalLIbrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    SceneManager *_sceneManager = nullptr;

    // UI entities
    size_t _titleEntity = 0;
    size_t _backInstructionEntity = 0;

    // Key mapping entities
    size_t _moveUpButtonEntity = 0;
    size_t _moveDownButtonEntity = 0;
    size_t _moveLeftButtonEntity = 0;
    size_t _moveRightButtonEntity = 0;
    size_t _actionButtonEntity = 0;
    size_t _specialActionButtonEntity = 0;

    // Colorblind entities
    size_t _colorblindButtonEntity = 0;
    size_t _colorblindPreviewEntity = 0;

    // Reset/Save buttons
    size_t _resetButtonEntity = 0;
    size_t _saveButtonEntity = 0;

    // State
    bool _isCapturingKey = false;
    GameAction _capturingAction = GameAction::MOVE_UP;
    size_t _capturingButtonEntity = 0;
};

} // namespace scene
} // namespace bomberman

#endif // BOMBERMAN_SETTINGSSCENE_HPP
