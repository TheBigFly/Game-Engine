/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Comp_UIOverlay - Component for UI overlay panels (pause menu, respawn, level transition)
*/

#ifndef COMP_UIOVERLAY_HPP
#define COMP_UIOVERLAY_HPP

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace ecs {
namespace component {

enum class OverlayType : uint8_t {
    NONE = 0,
    PAUSE_MENU,
    RESPAWN,
    LEVEL_TRANSITION
};

struct UIOverlayButton {
    std::string label;
    float x;
    float y;
    float width;
    float height;
    bool isSelected = false;
    int r = 255, g = 255, b = 255;
    int bgR = 50, bgG = 50, bgB = 50, bgA = 180;
    int selectedBgR = 0, selectedBgG = 100, selectedBgB = 0, selectedBgA = 220;
};

struct UIOverlayText {
    std::string content;
    float x;
    float y;
    float scale;
    int r = 255, g = 255, b = 255;
};

struct UIOverlay {
    OverlayType type = OverlayType::NONE;
    bool isVisible = false;

    // Background overlay
    int bgR = 0, bgG = 0, bgB = 0, bgA = 200;

    // Texts to display
    std::vector<UIOverlayText> texts;

    // Buttons
    std::vector<UIOverlayButton> buttons;
    int selectedButtonIndex = 0;

    // Progress bar (for respawn)
    bool showProgressBar = false;
    float progressBarX = 250.0f;
    float progressBarY = 330.0f;
    float progressBarWidth = 300.0f;
    float progressBarHeight = 20.0f;
    float progressValue = 0.0f; // 0.0 to 1.0

    // Level transition specific
    uint8_t completedLevel = 0;
    uint8_t nextLevel = 0;
    uint8_t totalPlayerCount = 0;
    uint8_t readyPlayerCount = 0;
    std::array<uint32_t, 4> playerScores = {0, 0, 0, 0};
    std::array<bool, 4> playerReadyStates = {false, false, false, false};
    bool isLocalPlayerReady = false;

    UIOverlay() = default;
};

} // namespace component
} // namespace ecs

#endif // COMP_UIOVERLAY_HPP
