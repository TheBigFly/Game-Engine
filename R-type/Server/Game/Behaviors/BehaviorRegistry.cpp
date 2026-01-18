/*
** EPITECH PROJECT, 2025
** RType
** File description:
** BehaviorRegistry - Implementation
*/

#include "BehaviorRegistry.hpp"
#include "../GameConfig.hpp"
#include "BossBehavior.hpp"
#include "FinalBossBehavior.hpp"
#include "LinearBehavior.hpp"
#include "PodBehavior.hpp"
#include "ShooterBehavior.hpp"
#include "ZigzagBehavior.hpp"

namespace rtype {
namespace behavior {

void BehaviorRegistry::initializeDefaultBehaviors() {
    registerBehavior("linear", std::make_unique<LinearBehavior>(-100.0f));
    registerBehavior("zigzag", std::make_unique<ZigzagBehavior>(-200.0f, 150.0f, 3.0f));
    registerBehavior("shooter", std::make_unique<ShooterBehavior>(-80.0f, 0.7f, 2.0f));
    registerBehavior("boss", std::make_unique<BossBehavior>(-50.0f, 0.75f, 1.0f, 80.0f));
    registerBehavior("boss_final",
                     std::make_unique<FinalBossBehavior>(-40.0f, 0.70f, 0.8f, 100.0f));
    registerBehavior(
        "pod", std::make_unique<PodBehavior>(config::POD_SPEED, config::POD_FIRE_COOLDOWN, 40.0f));
}

} // namespace behavior
} // namespace rtype
