/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** LobbyListScene - Scene displaying available lobbies to join
*/

#ifndef BOMBERMAN_LOBBYLISTSCENE_HPP
#define BOMBERMAN_LOBBYLISTSCENE_HPP

#include "../../Lib/Ecs/Systems/IScene.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"
#include "../../Lib/Network/Interface/INetworkFactory.hpp"
#include "../../Client/InputManager.hpp"
#include "../../Client/LobbyClient.hpp"
#include "../../Client/SceneManager.hpp"
#include <map>
#include <string>
#include <vector>

namespace bomberman {
namespace scene {

class LobbyListScene : public ecs::scene::IScene {
  public:
    LobbyListScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                   InputManager &inputManager, network::INetworkFactory &factory,
                   const std::string &host);
    ~LobbyListScene() override = default;

    void tick_run(Registry &registry) override;
    void onEnter(Registry &registry) override;
    void onExit(Registry &registry) override;
    void setSceneManager(SceneManager *manager) override { _sceneManager = manager; }
    SceneManager *getSceneManager() const override { return _sceneManager; }

  private:
    void refreshLobbyList(Registry &registry);
    void handleButtonClicks(Registry &registry);
    void clearLobbyEntities(Registry &registry);

    graphical_rtype::GraphicalLibrary &_graphical;
    LobbyClient &_lobby;
    InputManager &_inputManager;
    network::INetworkFactory &_factory;
    std::string _host;
    SceneManager *_sceneManager = nullptr;

    std::map<int, uint8_t> _buttonToLobbyId;
    bool _lobbyJoined = false;
    float _refreshTimer = 0.0f;
    static constexpr float REFRESH_INTERVAL = 2.0f;

    size_t _titleEntity = 0;
    size_t _instructionEntity = 0;
    size_t _backInstructionEntity = 0;
    std::vector<size_t> _lobbyEntities;
};

} // namespace scene
} // namespace bomberman

#endif // BOMBERMAN_LOBBYLISTSCENE_HPP
