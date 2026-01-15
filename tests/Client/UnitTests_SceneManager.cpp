#include <gtest/gtest.h>
#include "../../Client/SceneManager.hpp"
#include "../../Lib/Ecs/Systems/IScene.hpp" 
#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"

using namespace ecs;

class MockScene : public ecs::scene::IScene {
public:
    bool onEnterCalled = false;
    bool onExitCalled = false;
    bool tickCalled = false;
    SceneManager* manager = nullptr;

    void onEnter(Registry &registry) override { onEnterCalled = true; }
    void onExit(Registry &registry) override { onExitCalled = true; }
    void tick_run(Registry &registry) override { tickCalled = true; }
    void render(Registry &registry) override { }
    
    void setSceneManager(SceneManager* mgr) override { manager = mgr; }
    
    SceneManager* getSceneManager() const override { return manager; }
};

class SceneManagerTest : public ::testing::Test {
protected:
    Registry registry;
    SceneManager* sceneManager;

    void SetUp() override {
        registry.register_component<component::SceneEntity>();
        sceneManager = new SceneManager(registry);
    }

    void TearDown() override {
        delete sceneManager;
    }
};

TEST_F(SceneManagerTest, SwitchSceneLifecycle) {
    auto scene1 = std::make_unique<MockScene>();
    auto scene2 = std::make_unique<MockScene>();
    
    MockScene* ptrScene1 = scene1.get();
    MockScene* ptrScene2 = scene2.get();

    sceneManager->switchScene(std::move(scene1));
    EXPECT_TRUE(sceneManager->hasScene()); 
    
    sceneManager->processPendingSwitch(registry);
    
    EXPECT_TRUE(ptrScene1->onEnterCalled);
    EXPECT_EQ(ptrScene1->manager, sceneManager);

    sceneManager->switchScene(std::move(scene2));
    sceneManager->processPendingSwitch(registry);

    EXPECT_TRUE(ptrScene1->onExitCalled);
    EXPECT_TRUE(ptrScene2->onEnterCalled);
}

TEST_F(SceneManagerTest, TickPropagatesToCurrentScene) {
    auto scene = std::make_unique<MockScene>();
    MockScene* ptrScene = scene.get();

    sceneManager->switchScene(std::move(scene));
    sceneManager->processPendingSwitch(registry);

    sceneManager->tick_run(registry);
    EXPECT_TRUE(ptrScene->tickCalled);
}

TEST_F(SceneManagerTest, CleanupEntitiesOnSwitch) {
    auto entityMenu = registry.spawn_entity();
    registry.add_component(entityMenu, component::SceneEntity(component::SceneType::MainMenu));

    auto entityGame = registry.spawn_entity();
    registry.add_component(entityGame, component::SceneEntity(component::SceneType::Game));

    auto entityGlobal = registry.spawn_entity();
    registry.add_component(entityGlobal, component::SceneEntity(component::SceneType::Global));

    sceneManager->switchScene(std::make_unique<MockScene>());
    sceneManager->processPendingSwitch(registry); 
    
    sceneManager->switchScene(std::make_unique<MockScene>());
    sceneManager->processPendingSwitch(registry);

    auto &sceneEntities = registry.get_components<component::SceneEntity>();
    
    EXPECT_FALSE(sceneEntities[entityMenu].has_value());
    EXPECT_FALSE(sceneEntities[entityGame].has_value());
    EXPECT_TRUE(sceneEntities[entityGlobal].has_value());
}