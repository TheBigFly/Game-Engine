#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP
    #include "AScene.hpp"
    #include <memory>
    #include <iostream>

class SceneManager {
public:
    SceneManager() = default;
    ~SceneManager() = default;

    void switchScene(std::unique_ptr<ecs::scene::AScene> newScene) {
        std::cout << "[SceneManager] switchScene() called - deferring to next update" << std::endl;
        _pendingScene = std::move(newScene);
    }

    void update(float deltaTime) {
        if (_pendingScene) {
            std::cout << "[SceneManager] Applying deferred scene switch" << std::endl;
            if (_currentScene) {
                std::cout << "[SceneManager] Exiting old scene" << std::endl;
                _currentScene->onExit();
                _currentScene->setSceneManager(nullptr);
            }

            _currentScene = std::move(_pendingScene);
            _pendingScene.reset();

            if (_currentScene) {
                std::cout << "[SceneManager] Entering new scene" << std::endl;
                _currentScene->setSceneManager(this);
                _currentScene->onEnter();
                std::cout << "[SceneManager] New scene entered successfully" << std::endl;
            } else {
                std::cout << "[SceneManager] ERROR: New scene is null!" << std::endl;
            }
        }

        if (_currentScene) {
            _currentScene->update(deltaTime);
        } else {
            std::cout << "[SceneManager] WARNING: update() called but _currentScene is null!" << std::endl;
        }
    }

    void render() {
        if (_currentScene) {
            _currentScene->render();
        } else {
            std::cout << "[SceneManager] WARNING: render() called but _currentScene is null!" << std::endl;
        }
    }

    bool hasScene() const {
        return _currentScene != nullptr;
    }

private:
    std::unique_ptr<ecs::scene::AScene> _currentScene;
    std::unique_ptr<ecs::scene::AScene> _pendingScene;
};

#endif // SCENEMANAGER_HPP