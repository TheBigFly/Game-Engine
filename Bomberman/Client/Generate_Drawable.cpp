/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Generate_Drawable - Implementation
*/

#include "Generate_Drawable.hpp"
#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"
#include "BombermanGameClient.hpp"

namespace bomberman {

// Players - TODO: Update with actual sprite paths when available
ecs::component::Drawable Generate_Drawable::Generate_Player1(int cellsize) {
    // Blue player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 10;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 1;
    int left_corner_height = 1;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_Player2(int cellsize) {
    // Red player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 10;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 1;
    int left_corner_height = 133;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_Player3(int cellsize) {
    // Green player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 10;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 1;
    int left_corner_height = 265;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_Player4(int cellsize) {
    // Yellow player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 10;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 1;
    int left_corner_height = 397;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_IconPlayer1(int hud_size) {
    // Blue player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 100; // HUD layer
    int width = hud_size;
    int height = hud_size;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 265;
    int left_corner_height = 100;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_IconPlayer2(int hud_size) {
    // Red player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 100; // HUD layer
    int width = hud_size;
    int height = hud_size;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 265;
    int left_corner_height = 232;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_IconPlayer3(int hud_size) {
    // Green player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 100; // HUD layer
    int width = hud_size;
    int height = hud_size;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 265;
    int left_corner_height = 364;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_IconPlayer4(int hud_size) {
    // Yellow player
    std::string texture_path = "Bomberman/Client/Assets/sprites/Player.png";
    int layer = 100; // HUD layer
    int width = hud_size;
    int height = hud_size;
    int rect_height = 32;
    int rect_width = 32;
    int left_corner_width = 265;
    int left_corner_height = 496;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_heart(int hud_size) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/heart.png";
    int layer = 100; // HUD layer (above everything)
    int width = hud_size;
    int height = hud_size;
    int rect_height = 225;
    int rect_width = 225;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_HudBackground(int width, int height) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/hud_bg.png";
    int layer = 99; // HUD background layer (below HUD elements)
    int rect_height = 1;
    int rect_width = 1;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_HudPowerupBomb(int hud_size) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/POW.png";
    int layer = 100;
    int width = hud_size;
    int height = hud_size;
    int rect_height = 862;
    int rect_width = 862;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_HudPowerupFlame(int hud_size) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 100;
    int width = hud_size;
    int height = hud_size;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 272;
    int left_corner_height = 119;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_HudPowerupSpeed(int hud_size) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/powerup_dash.png";
    int layer = 100;
    int width = hud_size;
    int height = hud_size;
    int rect_height = 159;
    int rect_width = 159;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

// Game elements - Bombs render above walls (layer 4)
ecs::component::Drawable Generate_Drawable::Generate_Bomb(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 4;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 17;
    int left_corner_width = 272;
    int left_corner_height = 102;
    float scale = -1.0f;
    int nb_sprites = 3;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale, nb_sprites);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_Explosion(int cellsize) {
    return Generate_ExplosionCenter(cellsize);
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionCenter(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 5;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 340;
    int left_corner_height = 102;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionHorizontal(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 5;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 340;
    int left_corner_height = 102;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_ExplosionVertical(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 5;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 340;
    int left_corner_height = 102;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

// Walls - render below bombs (layer 2)
ecs::component::Drawable Generate_Drawable::Generate_WallIndestructible(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 2;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 272;
    int left_corner_height = 187;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_WallDestructible(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 2;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 272;
    int left_corner_height = 170;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_Floor(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 1; // Background layer
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 340;
    int left_corner_height = 17;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

// Powerups - render above walls, below bombs (layer 3)
ecs::component::Drawable Generate_Drawable::Generate_PowerupBomb(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/POW.png";
    int layer = 3;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 862;
    int rect_width = 862;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_PowerupFlame(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/tiles.png";
    int layer = 3;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 16;
    int rect_width = 16;
    int left_corner_width = 272;
    int left_corner_height = 119;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_PowerupSpeed(int cellsize) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/powerup_dash.png";
    int layer = 3;
    int width = cellsize;
    int height = cellsize;
    int rect_height = 159;
    int rect_width = 159;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_FlashOrange(int width, int height) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/flash_orange.png";
    int layer = 200; // Above everything (flash overlay)
    int rect_height = 1;
    int rect_width = 1;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

ecs::component::Drawable Generate_Drawable::Generate_FlashRed(int width, int height) {
    std::string texture_path = "Bomberman/Client/Assets/sprites/flash_red.png";
    int layer = 200; // Above everything (flash overlay)
    int rect_height = 1;
    int rect_width = 1;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = -1.0f;
    ecs::component::Drawable draw(texture_path, layer, width, height, rect_height, rect_width,
                                  left_corner_width, left_corner_height, scale);

    return draw;
}

} // namespace bomberman