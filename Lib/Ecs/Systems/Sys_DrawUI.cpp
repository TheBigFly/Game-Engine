/*
** EPITECH PROJECT, 2025
** RType
** File description:
** Sys_DrawUI - System for rendering UI overlays implementation
*/

#include "Sys_DrawUI.hpp"
#include "../Components/Comp_UIOverlay.hpp"
#include "../Registry/Registry.hpp"
#include "../../Graphical/GraphicalLibrary.hpp"

namespace ecs {
namespace system {

DrawUI::DrawUI(graphical_rtype::IGraphicalLIbrary &graphLib) : _graphicalLib(graphLib) {}

void DrawUI::tick_run(Registry &registry) {
    auto &overlays = registry.get_components<component::UIOverlay>();

    for (size_t i = 0; i < overlays.size(); ++i) {
        if (!overlays[i].has_value())
            continue;

        auto &overlay = *overlays[i];
        if (!overlay.isVisible)
            continue;

        auto windowSize = _graphicalLib.getWindowSize();
        _graphicalLib.drawRectangle(0, 0, static_cast<float>(windowSize.first),
                                    static_cast<float>(windowSize.second), overlay.bgR, overlay.bgG,
                                    overlay.bgB, overlay.bgA);

        switch (overlay.type) {
        case component::OverlayType::PAUSE_MENU:
            renderPauseMenu(registry, i);
            break;
        case component::OverlayType::RESPAWN:
            renderRespawnOverlay(registry, i);
            break;
        case component::OverlayType::LEVEL_TRANSITION:
            renderLevelTransition(registry, i);
            break;
        default:
            break;
        }
    }
}

void DrawUI::renderPauseMenu(Registry &registry, size_t entityIdx) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    auto &overlay = *overlays[entityIdx];

    for (const auto &text : overlay.texts) {
        _graphicalLib.drawText(text.content, text.x, text.y, text.scale, text.r, text.g, text.b);
    }

    for (size_t i = 0; i < overlay.buttons.size(); ++i) {
        renderOverlayButton(overlay.buttons[i],
                            static_cast<int>(i) == overlay.selectedButtonIndex);
    }
}

void DrawUI::renderRespawnOverlay(Registry &registry, size_t entityIdx) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    auto &overlay = *overlays[entityIdx];

    for (const auto &text : overlay.texts) {
        _graphicalLib.drawText(text.content, text.x, text.y, text.scale, text.r, text.g, text.b);
    }

    if (overlay.showProgressBar) {
        renderProgressBar(overlay.progressBarX, overlay.progressBarY, overlay.progressBarWidth,
                          overlay.progressBarHeight, overlay.progressValue);
    }
}

void DrawUI::renderLevelTransition(Registry &registry, size_t entityIdx) {
    auto &overlays = registry.get_components<component::UIOverlay>();
    auto &overlay = *overlays[entityIdx];

    std::string title = "LEVEL " + std::to_string(overlay.completedLevel) + " COMPLETE!";
    _graphicalLib.drawText(title, 200, 50, 1.5f, 255, 255, 0);
    _graphicalLib.drawText("SCORES", 100, 120, 1.2f, 255, 255, 255);

    int yOffset = 160;
    int playerCount = (overlay.totalPlayerCount > 4) ? 4 : static_cast<int>(overlay.totalPlayerCount);
    for (int i = 0; i < playerCount; ++i) {
        std::string readyIndicator = overlay.playerReadyStates[i] ? "[READY]" : "[...]";
        std::string playerScore = "Player " + std::to_string(i + 1) + ": " +
                                  std::to_string(overlay.playerScores[i]) + " " + readyIndicator;
        int r = overlay.playerReadyStates[i] ? 0 : 255;
        int g = overlay.playerReadyStates[i] ? 255 : 255;
        int b = overlay.playerReadyStates[i] ? 0 : 255;
        _graphicalLib.drawText(playerScore, 100, yOffset, 1.0f, r, g, b);
        yOffset += 35;
    }

    std::string readyText = std::to_string(overlay.readyPlayerCount) + "/" +
                            std::to_string(overlay.totalPlayerCount) + " players ready";
    _graphicalLib.drawText(readyText, 100, yOffset + 20, 0.9f, 200, 200, 200);
    _graphicalLib.drawText("Choose an option:", 450, 180, 1.0f, 255, 255, 255);

    for (size_t i = 0; i < overlay.buttons.size(); ++i) {
        renderOverlayButton(overlay.buttons[i],
                            static_cast<int>(i) == overlay.selectedButtonIndex);
    }

    _graphicalLib.drawText("Click or use UP/DOWN + ENTER", 280, 520, 0.7f, 180, 180, 180);
    std::string yourStatus =
        overlay.isLocalPlayerReady ? "You are READY!" : "Press ENTER to confirm";
    _graphicalLib.drawText(yourStatus, 300, 480, 0.9f, overlay.isLocalPlayerReady ? 0 : 255,
                           overlay.isLocalPlayerReady ? 255 : 255,
                           overlay.isLocalPlayerReady ? 0 : 0);
}

void DrawUI::renderOverlayButton(const component::UIOverlayButton &button, bool isSelected) {
    if (isSelected) {
        _graphicalLib.drawRectangle(button.x, button.y, button.width, button.height,
                                    button.selectedBgR, button.selectedBgG, button.selectedBgB,
                                    button.selectedBgA);
    } else {
        _graphicalLib.drawRectangle(button.x, button.y, button.width, button.height, button.bgR,
                                    button.bgG, button.bgB, button.bgA);
    }

    int textR = isSelected ? 255 : 180;
    int textG = isSelected ? 255 : 180;
    int textB = isSelected ? (button.selectedBgG > 50 ? 0 : 100) : 180;
    _graphicalLib.drawText(button.label, button.x + 10, button.y + 10, 1.2f, textR, textG, textB);
}

void DrawUI::renderProgressBar(float x, float y, float width, float height, float progress) {
    _graphicalLib.drawRectangle(x, y, width, height, 50, 50, 50, 255);

    float fillWidth = width * progress;
    if (fillWidth > 0) {
        _graphicalLib.drawRectangle(x, y, fillWidth, height, 0, 200, 0, 255);
    }
}

} // namespace system
} // namespace ecs
