/*
** EPITECH PROJECT, 2025
** RType
** File description:
** SceneManager - Manages scene lifecycle and transitions
*/

#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include "../Ecs/Systems/IScene.hpp"
#include "../Ecs/Components/Comp_SceneEntity.hpp"
#include "../Ecs/Registry/Registry.hpp"
#include <iostream>
#include <memory>

class SceneManager {
  public:
    explicit SceneManager(Registry& registry);
    ~SceneManager() = default;

    void tick_run(Registry& registry);
    void render(Registry& registry);
    void switchScene(std::unique_ptr<ecs::scene::IScene> newScene);
    void processPendingSwitch(Registry& registry);
    bool hasScene() const;

  private:
    void cleanupSceneEntities(Registry& registry);

    Registry& _registry;
    std::unique_ptr<ecs::scene::IScene> _currentScene;
    std::unique_ptr<ecs::scene::IScene> _pendingScene;
    bool _hasPendingSwitch = false;
};

#endif // SCENEMANAGER_HPP