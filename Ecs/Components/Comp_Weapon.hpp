#ifndef COMP_WEAPONS_HPP
#define COMP_WEAPONS_HPP

namespace ecs {
    namespace component {

        struct Weapon {
            float damage;
            float fireRate;

            Weapon(float _damage = 10.0f, float _fireRate = 1.0f)
                : damage(_damage), fireRate(_fireRate) {}
        };
    }
}
#endif