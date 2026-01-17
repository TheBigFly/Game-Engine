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

    ecs::component::Drawable Generate_hud_heart(int hud_size);
};

} // namespace bomberman

#endif /* !BOMBERMAN_GENERATE_DRAWABLE_HPP_ */