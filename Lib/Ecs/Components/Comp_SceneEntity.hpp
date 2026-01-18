/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Comp_SceneEntity - Tag component to associate entities with scenes
*/

#ifndef COMP_SCENEENTITY_HPP
#define COMP_SCENEENTITY_HPP

#define WINDOW_WIDTH 800.0f

namespace ecs {
namespace component {

enum class SceneType {
    Global,
    MainMenu,
    CreateLobby,
    LobbyList,
    WaitingRoom,
    Game,
    GameResult,
    ChangeName,
    Settings
};

struct SceneEntity {
    SceneType scene = SceneType::Global;

    SceneEntity() = default;
    explicit SceneEntity(SceneType s) : scene(s) {}
};

} // namespace component
} // namespace ecs
#endif // COMP_SCENEENTITY_HPP