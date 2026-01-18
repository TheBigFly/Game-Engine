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
#include <string>

namespace ecs {
namespace factory {

class UIOverlayFactory {
  public:
    static size_t createPauseMenuOverlay(Registry &registry) {
        size_t entity = registry.spawn_entity();

        component::UIOverlay overlay;
        overlay.type = component::OverlayType::PAUSE_MENU;
        overlay.isVisible = false;
        overlay.bgA = 200;

        // Title text
        overlay.texts.push_back({"PAUSED", 310, 150, 2.5f, 255, 255, 255});

        // Instructions
        overlay.texts.push_back({"Press ESC to resume", 290, 420, 0.8f, 150, 150, 150});
        overlay.texts.push_back({"Use UP/DOWN + ENTER or click", 240, 450, 0.7f, 120, 120, 120});

        // Resume button
        component::UIOverlayButton resumeBtn;
        resumeBtn.label = "RESUME";
        resumeBtn.x = 300;
        resumeBtn.y = 250;
        resumeBtn.width = 200;
        resumeBtn.height = 50;
        resumeBtn.selectedBgR = 0;
        resumeBtn.selectedBgG = 100;
        resumeBtn.selectedBgB = 0;
        overlay.buttons.push_back(resumeBtn);

        // Quit button
        component::UIOverlayButton quitBtn;
        quitBtn.label = "QUIT";
        quitBtn.x = 300;
        quitBtn.y = 320;
        quitBtn.width = 200;
        quitBtn.height = 50;
        quitBtn.selectedBgR = 100;
        quitBtn.selectedBgG = 0;
        quitBtn.selectedBgB = 0;
        overlay.buttons.push_back(quitBtn);

        registry.add_component<component::UIOverlay>(entity, std::move(overlay));
        return entity;
    }

    static size_t createRespawnOverlay(Registry &registry) {
        size_t entity = registry.spawn_entity();

        component::UIOverlay overlay;
        overlay.type = component::OverlayType::RESPAWN;
        overlay.isVisible = false;
        overlay.bgA = 180;

        // Title
        overlay.texts.push_back({"YOU DIED", 280, 200, 2.0f, 255, 50, 50});
        // Countdown text (will be updated dynamically)
        overlay.texts.push_back({"Respawning in 0s", 280, 280, 1.2f, 255, 255, 255});
        // Hint
        overlay.texts.push_back({"Your team is still fighting!", 260, 380, 0.8f, 180, 180, 180});

        // Progress bar
        overlay.showProgressBar = true;
        overlay.progressBarX = 250;
        overlay.progressBarY = 330;
        overlay.progressBarWidth = 300;
        overlay.progressBarHeight = 20;
        overlay.progressValue = 0.0f;

        registry.add_component<component::UIOverlay>(entity, std::move(overlay));
        return entity;
    }

    static size_t createLevelTransitionOverlay(Registry &registry) {
        size_t entity = registry.spawn_entity();

        component::UIOverlay overlay;
        overlay.type = component::OverlayType::LEVEL_TRANSITION;
        overlay.isVisible = false;
        overlay.bgA = 200;

        // Continue button
        component::UIOverlayButton continueBtn;
        continueBtn.label = "CONTINUE";
        continueBtn.x = 430;
        continueBtn.y = 220;
        continueBtn.width = 220;
        continueBtn.height = 40;
        continueBtn.selectedBgR = 80;
        continueBtn.selectedBgG = 80;
        continueBtn.selectedBgB = 0;
        overlay.buttons.push_back(continueBtn);

        // Leave button
        component::UIOverlayButton leaveBtn;
        leaveBtn.label = "LEAVE";
        leaveBtn.x = 430;
        leaveBtn.y = 270;
        leaveBtn.width = 220;
        leaveBtn.height = 40;
        leaveBtn.selectedBgR = 80;
        leaveBtn.selectedBgG = 30;
        leaveBtn.selectedBgB = 30;
        overlay.buttons.push_back(leaveBtn);

        registry.add_component<component::UIOverlay>(entity, std::move(overlay));
        return entity;
    }

    static void updateRespawnOverlay(Registry &registry, size_t entity, float timeRemaining,
                                     float totalTime) {
        auto &overlays = registry.get_components<component::UIOverlay>();
        if (entity >= overlays.size() || !overlays[entity].has_value())
            return;

        auto &overlay = *overlays[entity];
        if (overlay.type != component::OverlayType::RESPAWN)
            return;

        // Update countdown text
        int secondsLeft = static_cast<int>(timeRemaining) + 1;
        if (overlay.texts.size() > 1) {
            overlay.texts[1].content = "Respawning in " + std::to_string(secondsLeft) + "s";
        }

        // Update progress bar
        if (totalTime > 0.0f) {
            overlay.progressValue = 1.0f - (timeRemaining / totalTime);
        }
    }

    static void updateLevelTransitionOverlay(Registry &registry, size_t entity, uint8_t completedLevel,
                                             uint8_t nextLevel, uint8_t totalPlayers,
                                             uint8_t readyPlayers,
                                             const std::array<uint32_t, 4> &scores,
                                             const std::array<bool, 4> &readyStates,
                                             bool isLocalReady) {
        auto &overlays = registry.get_components<component::UIOverlay>();
        if (entity >= overlays.size() || !overlays[entity].has_value())
            return;

        auto &overlay = *overlays[entity];
        if (overlay.type != component::OverlayType::LEVEL_TRANSITION)
            return;

        overlay.completedLevel = completedLevel;
        overlay.nextLevel = nextLevel;
        overlay.totalPlayerCount = totalPlayers;
        overlay.readyPlayerCount = readyPlayers;
        overlay.playerScores = scores;
        overlay.playerReadyStates = readyStates;
        overlay.isLocalPlayerReady = isLocalReady;
    }
};

} // namespace factory
} // namespace ecs

#endif // UIOVERLAYFACTORY_HPP
