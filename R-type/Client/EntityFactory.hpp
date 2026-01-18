/*
** EPITECH PROJECT, 2025
** RType
** File description:
** EntityFactory - Centralized entity creation for UI elements
*/

#ifndef ENTITYFACTORY_HPP
#define ENTITYFACTORY_HPP

#include <string>

#include "Ecs/Components/Comp_Button.hpp"
#include "Ecs/Components/Comp_Drawable.hpp"
#include "Ecs/Components/Comp_Position.hpp"
#include "Ecs/Components/Comp_SceneEntity.hpp"
#include "Ecs/Components/Comp_Scrolling.hpp"
#include "Ecs/Components/Comp_Sound.hpp"
#include "Ecs/Components/Comp_Text.hpp"
#include "Ecs/Registry/Registry.hpp"

namespace ecs {

class EntityFactory {
  public:
    static size_t createText(Registry &registry, const std::string &text, float x, float y,
                             float scale, component::SceneType scene);

    static size_t createText(Registry &registry, const std::string &text, float x, float y,
                             int fontSize, float scale, component::SceneType scene);

    static size_t createButton(Registry &registry, const std::string &text, float x, float y,
                               int buttonId, float width, float height, component::SceneType scene);

    static size_t createSprite(Registry &registry, const std::string &texturePath, float x, float y,
                               int width, int height, int layer, component::SceneType scene);

    static size_t createSprite(Registry &registry, const std::string &texturePath, float x, float y,
                               int width, int height, int rectWidth, int rectHeight, int rectX,
                               int rectY, int layer, float scale, component::SceneType scene);

    static size_t createButtonSprite(Registry &registry, const std::string &texturePath, float x,
                                     float y, int width, int height, int rectWidth, int rectHeight,
                                     int rectX, int rectY, int layer, float scale,
                                     component::SceneType scene);

    static size_t createBackground(Registry &registry, const std::string &texturePath, float x,
                                   float y, int width, int height, float speedX,
                                   float resetThreshold, float resetOffset,
                                   component::SceneType scene);

    static size_t createSoundEntity(Registry &registry, component::SceneType scene);

    static void requestSound(Registry &registry, size_t entityId, component::Sound_type soundType);
};
} // namespace ecs
#endif // ENTITYFACTORY_HPP