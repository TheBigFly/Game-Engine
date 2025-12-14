#include "Sys_ButtonInteraction.hpp"

namespace ecs {
    namespace system {
        ButtonInteraction::ButtonInteraction(graphical_rtype::GraphicalLibrary& _graphical)
            : _graphical(_graphical)
        {
        }

        void ButtonInteraction::tick_run(Registry& registry)
        {
            auto& buttons = registry.get_components<component::Button>();
            auto& positions = registry.get_components<component::Position>();
            auto mousePos = _graphical.getMousePosition();

            for (size_t i = 0; i < buttons.size() && i < positions.size(); i++) {
                if (buttons[i] && positions[i]) {
                    auto& button = *buttons[i];
                    auto& pos = *positions[i];

                    if (!button.isEnabled) {
                        button.isHovered = false;
                        continue;
                    }

                    button.isHovered = isMouseOverButton(
                        pos.x,
                        pos.y,
                        button.width,
                        button.height
                    );

                    if (button.isHovered && button.buttonId >= 0) {
                        bool currentMouseState = _graphical.isMouseButtonPressed(0);
                        bool previousMouseState = _previousMouseState[button.buttonId];
                        _previousMouseState[button.buttonId] = currentMouseState;

                        if (currentMouseState && !previousMouseState) {
                            auto it = _callbacks.find(button.buttonId);
                            if (it != _callbacks.end() && it->second) {
                                it->second();
                            }
                        }
                    }
                }
            }
        }

        void ButtonInteraction::registerCallback(int buttonId, std::function<void()> callback)
        {
            _callbacks[buttonId] = callback;
        }

        void ButtonInteraction::clearCallbacks()
        {
            _callbacks.clear();
            _previousMouseState.clear();
        }

        bool ButtonInteraction::isMouseOverButton(float x, float y, float width, float height)
        {
            auto mousePos = _graphical.getMousePosition();
            return (mousePos.first >= x && mousePos.first <= x + width &&
                    mousePos.second >= y && mousePos.second <= y + height);
        }
    }
}