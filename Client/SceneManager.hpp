#ifndef SCENEMANAGER_HPP
#define SCENEMANAGER_HPP
    #include "AScene.hpp"
    #include <memory>

class SceneManager {
public:
    SceneManager() = default;
    ~SceneManager() = default;

    void switchScene(std::unique_ptr<ecs::scene::AScene> newScene) {
        if (_currentScene) {
            _currentScene->onExit();
            _currentScene->setSceneManager(nullptr);
        }

        _currentScene = std::move(newScene);
        if (_currentScene) {
            _currentScene->setSceneManager(this);
            _currentScene->onEnter();
        }
    }

    void update(float deltaTime) {
        if (_currentScene) {
            _currentScene->update(deltaTime);
        }
    }

    void render() {
        if (_currentScene) {
            _currentScene->render();
        }
    }

    bool hasScene() const {
        return _currentScene != nullptr;
    }

private:
    std::unique_ptr<ecs::scene::AScene> _currentScene;
};

#endif // SCENEMANAGER_HPP