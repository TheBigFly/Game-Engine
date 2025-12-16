#ifndef ASCENE_HPP
#define ASCENE_HPP

#include "Registry.hpp"
#include <memory>

class SceneManager;

namespace ecs {
namespace scene {

class AScene {
public:
    virtual ~AScene() = default;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;

    SceneManager *getSceneManager() const {
        return _sceneManager;
    }

    void setSceneManager(SceneManager *manager) {
        _sceneManager = manager;
    }

protected:
    std::unique_ptr<Registry> _registry;
    SceneManager *_sceneManager = nullptr;
};

} // namespace scene
} // namespace ecs

#endif // ASCENE_HPP