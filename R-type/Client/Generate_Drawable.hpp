/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Generate_Drawable
*/

#ifndef GENERATE_DRAWABLE_HPP_
#define GENERATE_DRAWABLE_HPP_
#include "Ecs/Components/Comp_Drawable.hpp"

namespace ecs {
namespace component {
class Generate_Drawable {
  public:
    Generate_Drawable();
    ~Generate_Drawable();
    Drawable Generate_Player1();
    Drawable Generate_Player2();
    Drawable Generate_Player3();
    Drawable Generate_Player4();
    Drawable Generate_FastEnnemy();
    Drawable Generate_TankEnnemy();
    Drawable Generate_BasicEnnemy();
    Drawable Generate_ShootEnnemy();
    Drawable Generate_BossEnnemy();
    Drawable Generate_FinalBossEnnemy();
    Drawable Generate_FinalBossEnnemyLowHP();
    Drawable Generate_EnemyMissileHeavy();
    Drawable Generate_EnemyMissileStandard();
    Drawable Generate_PowerUp();
    Drawable Generate_Lazer();
    Drawable Generate_Missile1();
    Drawable Generate_Missile2();
    Drawable Generate_Pod_ally();
    Drawable Generate_Wall();
    Drawable Generate_Wall(float width, float height);
    Drawable Generate_Obstacle();
    Drawable Generate_Obstacle(float width, float height);
    Drawable Generate_PowerUpHealth();
    Drawable Generate_PowerUpWeapon();

  protected:
  private:
};
} // namespace component
} // namespace ecs
#endif /* !GENERATE_DRAWABLE_HPP_ */
