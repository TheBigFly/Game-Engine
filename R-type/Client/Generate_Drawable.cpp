/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Generate_Drawable
*/

#include "Generate_Drawable.hpp"
#include "Ecs/Components/Comp_Drawable.hpp"

namespace ecs {
namespace component {
Generate_Drawable::Generate_Drawable() {}

Generate_Drawable::~Generate_Drawable() {}
Drawable Generate_Drawable::Generate_Player1() {
    std::string texture_path = "R-type/Client/Assets/sprites/PlayerSpaceships.gif";
    int layer = 5;
    int width = 32;
    int height = 12;
    int rect_height = 12;
    int rect_width = 32;
    int left_corner_width = 67;
    int left_corner_height = 3;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_Player2() {
    std::string texture_path = "R-type/Client/Assets/sprites/PlayerSpaceships.gif";
    int layer = 5;
    int width = 32;
    int height = 12;
    int rect_height = 12;
    int rect_width = 32;
    int left_corner_width = 67;
    int left_corner_height = 20;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_Player3() {
    std::string texture_path = "R-type/Client/Assets/sprites/PlayerSpaceships.gif";
    int layer = 5;
    int width = 32;
    int height = 12;
    int rect_height = 12;
    int rect_width = 32;
    int left_corner_width = 67;
    int left_corner_height = 37;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_Player4() {
    std::string texture_path = "R-type/Client/Assets/sprites/PlayerSpaceships.gif";
    int layer = 5;
    int width = 32;
    int height = 12;
    int rect_height = 12;
    int rect_width = 32;
    int left_corner_width = 67;
    int left_corner_height = 54;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_FastEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Ennemy_Fast.gif";
    int layer = 5;
    int width = 32;
    int height = 30;
    int rect_height = 30;
    int rect_width = 32;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = 0.05f;
    int nb_sprites = 8;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale, nb_sprites);

    return draw;
}
Drawable Generate_Drawable::Generate_TankEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Ennemy_Tank.gif";
    int layer = 5;
    int width = 30;
    int height = 32;
    int rect_height = 32;
    int rect_width = 30;
    int left_corner_width = 34;
    int left_corner_height = 34;
    float scale = 0.1f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_ShootEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Ennemy_Shoot.gif";
    int layer = 5;
    int width = 29;
    int height = 28;
    int rect_height = 28;
    int rect_width = 29;
    int left_corner_width = 135;
    int left_corner_height = 36;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_PowerUp() {
    std::string texture_path = "R-type/Client/Assets/sprites/bullet.gif";
    int layer = 5;
    int width = 14;
    int height = 16;
    int rect_height = 16;
    int rect_width = 14;
    int left_corner_width = 52;
    int left_corner_height = 2;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_Lazer() {
    std::string texture_path = "R-type/Client/Assets/sprites/Lazer.gif";
    int layer = 5;
    int width = 50;
    int height = 5;
    int rect_height = 5;
    int rect_width = 50;
    int left_corner_width = 0;
    int left_corner_height = 40;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_BasicEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Ennemy_Basic.gif";
    int layer = 5;
    int width = 22;
    int height = 22;
    int rect_height = 22;
    int rect_width = 22;
    int left_corner_width = 7;
    int left_corner_height = 40;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
Drawable Generate_Drawable::Generate_BossEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Ennemy_Boss.gif";
    int layer = 5;
    int width = 162;
    int height = 203;
    int rect_height = 203;
    int rect_width = 162;
    int left_corner_width = 26;
    int left_corner_height = 860;
    float scale = 0.2f;
    int nb_sprites = 4;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale, nb_sprites);

    return draw;
}

Drawable Generate_Drawable::Generate_FinalBossEnnemy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Mothership.gif";
    int layer = 5;
    int width = 594;
    int height = 182;
    int rect_height = 182;
    int rect_width = 594;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = 0.30f;
    int nb_sprites = 1;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale, nb_sprites);

    return draw;
}

Drawable Generate_Drawable::Generate_FinalBossEnnemyLowHP() {
    std::string texture_path = "R-type/Client/Assets/sprites/Mothership.gif";
    int layer = 5;
    int width = 592;
    int height = 183;
    int rect_height = 183;
    int rect_width = 592;
    int left_corner_width = 2;
    int left_corner_height = 1243;
    float scale = 0.30f;
    int nb_sprites = 1;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale, nb_sprites);

    return draw;
}

Drawable Generate_Drawable::Generate_EnemyMissileHeavy() {
    std::string texture_path = "R-type/Client/Assets/sprites/Mothership.gif";
    int layer = 5;
    int width = 35;
    int height = 19;
    int rect_height = 19;
    int rect_width = 35;
    int left_corner_width = 151;
    int left_corner_height = 955;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_EnemyMissileStandard() {
    std::string texture_path = "R-type/Client/Assets/sprites/Mothership.gif";
    int layer = 5;
    int width = 37;
    int height = 12;
    int rect_height = 12;
    int rect_width = 37;
    int left_corner_width = 152;
    int left_corner_height = 993;
    float scale = 0.05f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_Missile1() {
    std::string texture_path = "R-type/Client/Assets/sprites/Player_missile.gif";
    int layer = 5;
    int width = 16;
    int height = 4;
    int rect_height = 4;
    int rect_width = 16;
    int left_corner_width = 249;
    int left_corner_height = 90;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_Missile2() {
    std::string texture_path = "R-type/Client/Assets/sprites/Player_missile.gif";
    int layer = 5;
    int width = 17;
    int height = 14;
    int rect_height = 14;
    int rect_width = 17;
    int left_corner_width = 232;
    int left_corner_height = 102;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_Pod_ally() {
    std::string texture_path = "R-type/Client/Assets/sprites/pod_ally.gif";
    int layer = 5;
    int width = 24;
    int height = 16;
    int rect_height = 16;
    int rect_width = 24;
    int left_corner_width = 157;
    int left_corner_height = 35;
    float scale = 0.05f;
    int nb_sprites = 6;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale, nb_sprites);

    return draw;
}

Drawable Generate_Drawable::Generate_Wall() { return Generate_Wall(200.0f, 80.0f); }

Drawable Generate_Drawable::Generate_Wall(float width, float height) {
    std::string texture_path = "R-type/Client/Assets/sprites/world_borders.png";
    int layer = 4;
    int w = static_cast<int>(width);
    int h = static_cast<int>(height);
    int rect_height = 16;
    int rect_width = 48;
    int left_corner_width = 0;
    int left_corner_height = 48;
    float scale = -1.0f;
    Drawable draw(texture_path, layer, w, h, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_Obstacle() { return Generate_Obstacle(64.0f, 64.0f); }

Drawable Generate_Drawable::Generate_Obstacle(float width, float height) {
    std::string texture_path = "R-type/Client/Assets/sprites/world_borders.png";
    int layer = 4;
    int w = static_cast<int>(width);
    int h = static_cast<int>(height);
    int rect_height = 22;
    int rect_width = 31;
    int left_corner_width = 495;
    int left_corner_height = 22;
    float scale = -1.0f;
    Drawable draw(texture_path, layer, w, h, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_PowerUpHealth() {
    std::string texture_path = "R-type/Client/Assets/sprites/PowerUp_Health.png";
    int layer = 5;
    int width = 20;
    int height = 20;
    int rect_height = 20;
    int rect_width = 20;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}

Drawable Generate_Drawable::Generate_PowerUpWeapon() {
    std::string texture_path = "R-type/Client/Assets/sprites/PowerUp_Weapon.png";
    int layer = 5;
    int width = 20;
    int height = 20;
    int rect_height = 20;
    int rect_width = 20;
    int left_corner_width = 0;
    int left_corner_height = 0;
    float scale = 0.025f;
    Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width,
                  left_corner_height, scale);

    return draw;
}
} // namespace component
} // namespace ecs
