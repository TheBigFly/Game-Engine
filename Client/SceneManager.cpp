/*
** EPITECH PROJECT, 2025
** RType
** File description:
** SceneManager - Implementation
*/

#include "SceneManager.hpp"

SceneManager::SceneManager(Registry& registry) : _registry(registry) {}

void SceneManager::tick_run(Registry& registry) {
    if (_currentScene) {
        _currentScene->tick_run(registry);
    }
}

void SceneManager::render(Registry& registry) {
    if (_currentScene) {
        _currentScene->render(registry);
    }
}

void SceneManager::switchScene(std::unique_ptr<ecs::scene::IScene> newScene) {
    _pendingScene = std::move(newScene);
    _hasPendingSwitch = true;
}

void SceneManager::processPendingSwitch(Registry& registry) {
    if (!_hasPendingSwitch || !_pendingScene) {
        return;
    }

    std::cout << "[SceneManager] Processing scene switch" << std::endl;

    if (_currentScene) {
        std::cout << "[SceneManager] Exiting old scene" << std::endl;
        _currentScene->onExit(registry);
        _currentScene->setSceneManager(nullptr);
        cleanupSceneEntities(registry);
    }

    _currentScene = std::move(_pendingScene);
    _hasPendingSwitch = false;

    if (_currentScene) {
        std::cout << "[SceneManager] Entering new scene" << std::endl;
        _currentScene->setSceneManager(this);
        _currentScene->onEnter(registry);
        std::cout << "[SceneManager] New scene entered successfully" << std::endl;
    }
}

bool SceneManager::hasScene() const {
    return _currentScene != nullptr || _hasPendingSwitch;
}

void SceneManager::cleanupSceneEntities(Registry& registry) {
    try {
        auto& sceneEntities = registry.get_components<ecs::component::SceneEntity>();
        auto& entityManager = registry.get_entity_manager();

        std::vector<size_t> entitiesToKill;

        for (size_t i = 0; i < sceneEntities.size(); ++i) {
            if (sceneEntities[i].has_value()) {
                if (sceneEntities[i]->scene != ecs::component::SceneType::Global) {
                    entitiesToKill.push_back(i);
                }
            }
        }

        for (size_t entity : entitiesToKill) {
            registry.kill_entity(entity);
        }

        std::cout << "[SceneManager] Cleaned up " << entitiesToKill.size()
                  << " scene entities" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "[SceneManager] Warning: Could not cleanup scene entities: "
                  << e.what() << std::endl;
    }
}