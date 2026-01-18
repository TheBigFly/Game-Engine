/*
** EPITECH PROJECT, 2025
** RType
** File description:
** UIOverlayFactory - Factory for creating UI overlay entities
*/

#ifndef UIOVERLAYFACTORY_HPP
#define UIOVERLAYFACTORY_HPP

#include "../Components/Comp_UIOverlay.hpp"
#include "../Registry/Registry.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace ecs {
namespace factory {

class UIOverlayFactory {
  public:
    static size_t createPauseMenuOverlay(Registry &registry);
    static size_t createRespawnOverlay(Registry &registry);
    static size_t createLevelTransitionOverlay(Registry &registry);

    static void updateRespawnOverlay(Registry &registry, size_t entity, float timeRemaining,
                                     float totalTime);
    static void updateLevelTransitionOverlay(Registry &registry, size_t entity, uint8_t completedLevel,
                                             uint8_t nextLevel, uint8_t totalPlayers,
                                             uint8_t readyPlayers,
                                             const std::array<uint32_t, 4> &scores,
                                             const std::array<bool, 4> &readyStates,
                                             bool isLocalReady);
};

} // namespace factory
} // namespace ecs

#endif // UIOVERLAYFACTORY_HPP
