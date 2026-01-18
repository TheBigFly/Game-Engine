/*
** EPITECH PROJECT, 2025
** RType
** File description:
** SceneManager - Manages scene lifecycle and transitions
*/

#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP

#include <iostream>
#include <memory>

#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/IScene.hpp"

class SceneManager {
  public:
    explicit SceneManager(Registry &registry);
    ~SceneManager() = default;

    void tick_run(Registry &registry);
    void render(Registry &registry);
    void switchScene(std::unique_ptr<ecs::scene::IScene> newScene);
    void processPendingSwitch(Registry &registry);
    bool hasScene() const;

  private:
    void cleanupSceneEntities(Registry &registry);

    Registry &_registry;
    std::unique_ptr<ecs::scene::IScene> _currentScene;
    std::unique_ptr<ecs::scene::IScene> _pendingScene;
    bool _hasPendingSwitch = false;
};

#endif // SCENEMANAGER_HPP