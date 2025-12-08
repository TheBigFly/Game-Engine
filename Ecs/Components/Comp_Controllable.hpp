#ifndef COMP_CONTROLLABLE_HPP
#define COMP_CONTROLLABLE_HPP

namespace ecs {
    namespace component {

        struct Controllable {
            bool moveUp;
            bool moveDown;
            bool moveLeft;
            bool moveRight;
            bool shoot;

            Controllable(bool _moveUp = false, bool _moveDown = false, bool _moveLeft = false, bool _moveRight = false, bool _shoot = false)
                : moveUp(_moveUp), moveDown(_moveDown), moveLeft(_moveLeft), moveRight(_moveRight), shoot(_shoot) {}
        };
    }
}
#endif