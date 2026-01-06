/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Generate_Drawable
*/

#include "Generate_Drawable.hpp"
#include "Comp_Drawable.hpp"

namespace ecs {
    namespace component {
        Generate_Drawable::Generate_Drawable()
        {
        }

        Generate_Drawable::~Generate_Drawable()
        {
        }
        Drawable Generate_Drawable::Generate_Player1()
        {
            std::string texture_path = "Client/Graphical/sprites/PlayerSpaceships.gif";
            int layer = 5;
            int width = 32;
            int height = 16;
            int rect_height = 16;
            int rect_width = 32;
            int left_corner_width = 67;
            int left_corner_height = 0;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_Player2()
        {
            std::string texture_path = "Client/Graphical/sprites/PlayerSpaceships.gif";
            int layer = 5;
            int width = 32;
            int height = 16;
            int rect_height = 16;
            int rect_width = 32;
            int left_corner_width = 67;
            int left_corner_height = 20;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_Player3()
        {
            std::string texture_path = "Client/Graphical/sprites/PlayerSpaceships.gif";
            int layer = 5;
            int width = 32;
            int height = 16;
            int rect_height = 16;
            int rect_width = 32;
            int left_corner_width = 67;
            int left_corner_height = 40;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_Player4()
        {
            std::string texture_path = "Client/Graphical/sprites/PlayerSpaceships.gif";
            int layer = 5;
            int width = 32;
            int height = 16;
            int rect_height = 16;
            int rect_width = 32;
            int left_corner_width = 67;
            int left_corner_height = 60;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_FastEnnemy()
        {
            std::string texture_path = "Client/Graphical/sprites/Ennemy_Fast.gif";
            int layer = 5;
            int width = 32;
            int height = 30;
            int rect_height = 30;
            int rect_width = 32;
            int left_corner_width = 0;
            int left_corner_height = 0;
            float scale = 0.05f;
            int nb_sprites = 8;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale, nb_sprites);

            return draw;
        }
        Drawable Generate_Drawable::Generate_TankEnnemy()
        {
            std::string texture_path = "Client/Graphical/sprites/Ennemy_Tank.gif";
            int layer = 5;
            int width = 30;
            int height = 32;
            int rect_height = 32;
            int rect_width = 30;
            int left_corner_width = 34;
            int left_corner_height = 34;
            float scale = 0.1f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_ShootEnnemy()
        {
            std::string texture_path = "Client/Graphical/sprites/Ennemy_Shoot.gif";
            int layer = 5;
            int width = 29;
            int height = 28;
            int rect_height = 28;
            int rect_width = 29;
            int left_corner_width = 135;
            int left_corner_height = 36;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_Bullet()
        {
            std::string texture_path = "Client/Graphical/sprites/bullet.gif";
            int layer = 5;
            int width = 14;
            int height = 16;
            int rect_height = 16;
            int rect_width = 14;
            int left_corner_width = 52;
            int left_corner_height = 2;
            float scale = 0.025f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_Lazer()
        {
            std::string texture_path = "Client/Graphical/sprites/Lazer.gif";
            int layer = 5;
            int width = 50;
            int height = 5;
            int rect_height = 5;
            int rect_width = 50;
            int left_corner_width = 0;
            int left_corner_height = 40;
            float scale = 0.025f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_BasicEnnemy()
        {
            std::string texture_path = "Client/Graphical/sprites/Ennemy_Basic.gif";
            int layer = 5;
            int width = 22;
            int height = 22;
            int rect_height = 22;
            int rect_width = 22;
            int left_corner_width = 7;
            int left_corner_height = 40;
            float scale = 0.05f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
        Drawable Generate_Drawable::Generate_BossEnnemy()
        {
            std::string texture_path = "Client/Graphical/sprites/Ennemy_Boss.gif";
            int layer = 5;
            int width = 155;
            int height = 203;
            int rect_height = 203;
            int rect_width = 155;
            int left_corner_width = 26;
            int left_corner_height = 2;
            float scale = 0.2f;
            Drawable draw(texture_path, layer, width, height, rect_height, rect_width, left_corner_width, left_corner_height, scale);

            return draw;
        }
    }
}