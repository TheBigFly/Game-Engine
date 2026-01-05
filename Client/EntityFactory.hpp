/*
** EPITECH PROJECT, 2025
** RType
** File description:
** EntityFactory - Centralized entity creation for UI elements
*/

#ifndef ENTITYFACTORY_HPP
#define ENTITYFACTORY_HPP

#include "../Ecs/Registry/Registry.hpp"
#include "../Ecs/Components/Comp_Position.hpp"
#include "../Ecs/Components/Comp_Text.hpp"
#include "../Ecs/Components/Comp_Button.hpp"
#include "../Ecs/Components/Comp_Drawable.hpp"
#include "../Ecs/Components/Comp_SceneEntity.hpp"
#include <string>

namespace ecs {

class EntityFactory {
  public:
    static size_t createText(Registry& registry,
                             const std::string& text,
                             float x,
                             float y,
                             float scale,
                             component::SceneType scene);

    static size_t createText(Registry& registry,
                             const std::string& text,
                             float x,
                             float y,
                             int fontSize,
                             float scale,
                             component::SceneType scene);

    static size_t createButton(Registry& registry,
                               const std::string& text,
                               float x,
                               float y,
                               int buttonId,
                               float width,
                               float height,
                               component::SceneType scene);

    static size_t createSprite(Registry& registry,
                               const std::string& texturePath,
                               float x,
                               float y,
                               int width,
                               int height,
                               int layer,
                               component::SceneType scene);

    static size_t createSprite(Registry& registry,
                               const std::string& texturePath,
                               float x,
                               float y,
                               int width,
                               int height,
                               int rectWidth,
                               int rectHeight,
                               int rectX,
                               int rectY,
                               int layer,
                               float scale,
                               component::SceneType scene);
};
} // namespace ecs
#endif // ENTITYFACTORY_HPP