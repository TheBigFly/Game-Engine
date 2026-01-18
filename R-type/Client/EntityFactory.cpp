/*
** EPITECH PROJECT, 2025
** RType
** File description:
** EntityFactory - Centralized entity creation implementation
*/

#include "EntityFactory.hpp"

namespace ecs {

size_t EntityFactory::createText(Registry &registry, const std::string &text, float x, float y,
                                 float scale, component::SceneType scene) {
    return createText(registry, text, x, y, 30, scale, scene);
}

size_t EntityFactory::createText(Registry &registry, const std::string &text, float x, float y,
                                 int fontSize, float scale, component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Text>(entity, component::Text(text, fontSize, scale));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createButton(Registry &registry, const std::string &text, float x, float y,
                                   int buttonId, float width, float height,
                                   component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Button>(entity, component::Button(width, height, buttonId));
    registry.add_component<component::Text>(entity, component::Text(text, 30, 1.0f));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createSprite(Registry &registry, const std::string &texturePath, float x,
                                   float y, int width, int height, int layer,
                                   component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Drawable>(
        entity, component::Drawable(texturePath, layer, width, height, height, width, 0, 0, 1.0f));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createSprite(Registry &registry, const std::string &texturePath, float x,
                                   float y, int width, int height, int rectWidth, int rectHeight,
                                   int rectX, int rectY, int layer, float scale,
                                   component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Drawable>(
        entity, component::Drawable(texturePath, layer, width, height, rectHeight, rectWidth, rectX,
                                    rectY, scale));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createButtonSprite(Registry &registry, const std::string &texturePath,
                                         float x, float y, int width, int height, int rectWidth,
                                         int rectHeight, int rectX, int rectY, int layer,
                                         float scale, component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Drawable>(
        entity, component::Drawable(texturePath, layer, width, height, rectHeight, rectWidth, rectX,
                                    rectY, scale, 0, 1));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createBackground(Registry &registry, const std::string &texturePath, float x,
                                       float y, int width, int height, float speedX,
                                       float resetThreshold, float resetOffset,
                                       component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Position>(entity, component::Position(x, y));
    registry.add_component<component::Drawable>(
        entity, component::Drawable(texturePath, 0, width, height, height, width, 0, 0, 1.0f));
    registry.add_component<component::Scrolling>(
        entity, component::Scrolling(speedX, 0.0f, resetThreshold, resetOffset, true));
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

size_t EntityFactory::createSoundEntity(Registry &registry, component::SceneType scene) {
    size_t entity = registry.spawn_entity();

    registry.add_component<component::Sound>(entity, component::Sound());
    registry.add_component<component::SceneEntity>(entity, component::SceneEntity(scene));

    return entity;
}

void EntityFactory::requestSound(Registry &registry, size_t entityId,
                                 component::Sound_type soundType) {
    auto &sounds = registry.get_components<component::Sound>();
    if (entityId < sounds.size() && sounds[entityId].has_value()) {
        sounds[entityId]->entity = soundType;
        sounds[entityId]->played = false;
    }
}
} // namespace ecs