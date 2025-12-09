/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** Sys_PlayerEvents
*/

#ifndef SYS_PLAYEREVENTS_HPP_
#define SYS_PLAYEREVENTS_HPP_
    #include <memory>
    #include "ISystem.hpp"
    #include "GraphicalLibrary.hpp"

namespace ecs {
    namespace system {
        enum Action {
            MOVE_UP,
            MOVE_DOWN,
            MOVE_LEFT,
            MOVE_RIGHT,
            SHOOT,
            EXIT,
            ACTION_COUNT
        };

        enum KeyState : char {
            KEY_UP,
            KEY_DOWN,
            KEY_PRESSED,
            KEY_RELEASED
        };

        struct player_keyboard {
            KeyState actions[ACTION_COUNT];
        };

        struct KeyBinding {
            int key;
            Action action;
        };

        class Sys_PlayerEvents : public ISystem {
            public:
                Sys_PlayerEvents(graphical_rtype::GraphicalLibrary& graphicalLib);
                ~Sys_PlayerEvents();
                void tick_run(Registry &registry) override;
                void get_player_events(Registry &registry);

            protected:
            private:
                player_keyboard player;
                std::unique_ptr<KeyBinding[]> bindings;
                graphical_rtype::GraphicalLibrary &_glib;
        };
    }
}
#endif /* !SYS_PLAYEREVENTS_HPP_ */