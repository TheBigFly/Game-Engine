/*
** EPITECH PROJECT, 2025
** RType
** File description:
** IScene - Interface for scenes as ECS systems
*/

#ifndef ISCENE_HPP
#define ISCENE_HPP

#include "ISystem.hpp"

class Registry;
class SceneManager;

namespace ecs {
namespace scene {

class IScene : public ISystem {
  public:
    virtual ~IScene() = default;

    virtual void onEnter(Registry& registry) = 0;
    virtual void onExit(Registry& registry) = 0;
    virtual void render(Registry& registry) {}

    virtual void setSceneManager(SceneManager* manager) = 0;
    virtual SceneManager* getSceneManager() const = 0;
};

} // namespace scene
} // namespace ecs
#endif // ISCENE_HPP