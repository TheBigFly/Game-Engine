/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Generate_Drawable - Factory for Bomberman drawable components
*/

#ifndef BOMBERMAN_GENERATE_DRAWABLE_HPP_
#define BOMBERMAN_GENERATE_DRAWABLE_HPP_

#include "../../Lib/Ecs/Components/Comp_Drawable.hpp"

namespace bomberman {

class Generate_Drawable {
  public:
    Generate_Drawable() = default;
    ~Generate_Drawable() = default;

    // Players
    ecs::component::Drawable Generate_Player1(int cellsize);
    ecs::component::Drawable Generate_Player2(int cellsize);
    ecs::component::Drawable Generate_Player3(int cellsize);
    ecs::component::Drawable Generate_Player4(int cellsize);
    ecs::component::Drawable Generate_IconPlayer1(int hud_size);
    ecs::component::Drawable Generate_IconPlayer2(int hud_size);
    ecs::component::Drawable Generate_IconPlayer3(int hud_size);
    ecs::component::Drawable Generate_IconPlayer4(int hud_size);

    // Game elements
    ecs::component::Drawable Generate_Bomb(int cellsize);
    ecs::component::Drawable Generate_Explosion(int cellsize);
    ecs::component::Drawable Generate_ExplosionCenter(int cellsize);
    ecs::component::Drawable Generate_ExplosionHorizontal(int cellsize);
    ecs::component::Drawable Generate_ExplosionVertical(int cellsize);

    // Walls
    ecs::component::Drawable Generate_WallIndestructible(int cellsize);
    ecs::component::Drawable Generate_WallDestructible(int cellsize);
    ecs::component::Drawable Generate_Floor(int cellsize);

    // Powerups
    ecs::component::Drawable Generate_PowerupBomb(int cellsize);
    ecs::component::Drawable Generate_PowerupFlame(int cellsize);
    ecs::component::Drawable Generate_PowerupSpeed(int cellsize);

    // HUD elements
    ecs::component::Drawable Generate_heart(int hud_size);
    ecs::component::Drawable Generate_HudBackground(int width, int height);
    ecs::component::Drawable Generate_HudPowerupBomb(int hud_size);
    ecs::component::Drawable Generate_HudPowerupFlame(int hud_size);
    ecs::component::Drawable Generate_HudPowerupSpeed(int hud_size);

    // Screen flash overlays
    ecs::component::Drawable Generate_FlashOrange(int width, int height);
    ecs::component::Drawable Generate_FlashRed(int width, int height);
};

} // namespace bomberman

#endif /* !BOMBERMAN_GENERATE_DRAWABLE_HPP_ */