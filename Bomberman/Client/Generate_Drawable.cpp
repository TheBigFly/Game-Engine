/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Generate_Drawable - Implementation
*/

#include "Generate_Drawable.hpp"

namespace bomberman {

// Scale to convert 32px sprites to 40px cells
static constexpr float SPRITE_SCALE = 1.25f;  // 40/32 = 1.25

// Players
ecs::component::Drawable Generate_Drawable::Generate_Player1() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/player1.png",
        10,    // layer (top)
        32,    // width
        32,    // height
        32,    // rect_height
        32,    // rect_width
        0,     // left_corner_width
        0,     // left_corner_height
        SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_Player2() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/player2.png",
        10, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_Player3() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/player3.png",
        10, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_Player4() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/player4.png",
        10, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

// Game elements
ecs::component::Drawable Generate_Drawable::Generate_Bomb() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/bomb.png",
        5,     // layer (below players)
        32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_Explosion() {
    return Generate_ExplosionCenter();
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionCenter() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/explosion_center.png",
        8,     // layer (above floor, below players)
        32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionHorizontal() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/explosion_horizontal.png",
        8, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionVertical() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/explosion_vertical.png",
        8, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

// Walls
ecs::component::Drawable Generate_Drawable::Generate_WallIndestructible() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/wall_indestructible.png",
        3,     // layer (below everything)
        32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_WallDestructible() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/wall_destructible.png",
        3, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_Floor() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/floor.png",
        1,     // layer (bottom)
        32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

// Powerups
ecs::component::Drawable Generate_Drawable::Generate_PowerupBomb() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/powerup_bomb.png",
        6,     // layer
        32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_PowerupFlame() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/powerup_flame.png",
        6, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

ecs::component::Drawable Generate_Drawable::Generate_PowerupSpeed() {
    return ecs::component::Drawable(
        "Bomberman/Client/Assets/sprites/powerup_speed.png",
        6, 32, 32, 32, 32, 0, 0, SPRITE_SCALE
    );
}

} // namespace bomberman
