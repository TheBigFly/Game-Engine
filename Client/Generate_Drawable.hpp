/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Generate_Drawable
*/

#ifndef GENERATE_DRAWABLE_HPP_
#define GENERATE_DRAWABLE_HPP_
#include "Comp_Drawable.hpp"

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
                Drawable Generate_Bullet();
                Drawable Generate_Lazer();

            protected:
            private:
        };
    }
}
#endif /* !GENERATE_DRAWABLE_HPP_ */
