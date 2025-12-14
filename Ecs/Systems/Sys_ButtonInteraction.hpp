#ifndef SYS_BUTTONINTERACTION_HPP
#define SYS_BUTTONINTERACTION_HPP

#include "../Registry/Registry.hpp"
#include "../Components/Comp_Button.hpp"
#include "../Components/Comp_Position.hpp"
#include "../../Client/Graphical/GraphicalLibrary.hpp"
#include <functional>
#include <map>

namespace ecs {
    namespace system {
        class ButtonInteraction {
        public:
            ButtonInteraction(graphical_rtype::GraphicalLibrary& _graphical);
            ~ButtonInteraction() = default;
            void tick_run(Registry& registry);

            void registerCallback(int buttonId, std::function<void()> callback);
            void clearCallbacks();

        private:
            bool isMouseOverButton(float x, float y, float width, float height);

            graphical_rtype::GraphicalLibrary& _graphical;
            std::map<int, std::function<void()>> _callbacks;
            std::map<int, bool> _previousMouseState;
        };
    }
}

#endif // SYS_BUTTONINTERACTION_HPP
