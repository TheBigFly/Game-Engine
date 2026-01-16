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
    ecs::component::Drawable Generate_Player1();
    ecs::component::Drawable Generate_Player2();
    ecs::component::Drawable Generate_Player3();
    ecs::component::Drawable Generate_Player4();

    // Game elements
    ecs::component::Drawable Generate_Bomb();
    ecs::component::Drawable Generate_Explosion();
    ecs::component::Drawable Generate_ExplosionCenter();
    ecs::component::Drawable Generate_ExplosionHorizontal();
    ecs::component::Drawable Generate_ExplosionVertical();

    // Walls
    ecs::component::Drawable Generate_WallIndestructible();
    ecs::component::Drawable Generate_WallDestructible();
    ecs::component::Drawable Generate_Floor();

    // Powerups
    ecs::component::Drawable Generate_PowerupBomb();
    ecs::component::Drawable Generate_PowerupFlame();
    ecs::component::Drawable Generate_PowerupSpeed();
};

} // namespace bomberman

#endif /* !BOMBERMAN_GENERATE_DRAWABLE_HPP_ */
