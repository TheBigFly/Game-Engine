/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** Sys_PlayerEvents
*/

#include "Sys_PlayerEvents.hpp"
#include <memory>
#include "GraphicalLibrary.hpp"

namespace ecs {
    namespace system {
        Sys_PlayerEvents::Sys_PlayerEvents(graphical_rtype::GraphicalLibrary& graphicalLib) : _glib(graphicalLib){
            this->bindings = std::make_unique<KeyBinding[]>(ACTION_COUNT);
            this->bindings[0] = {'Z', MOVE_UP};
            this->bindings[1] = {'S', MOVE_DOWN};
            this->bindings[2] = {'Q', MOVE_LEFT};
            this->bindings[3] = {'D', MOVE_RIGHT};
            this->bindings[4] = {' ', SHOOT};
            this->bindings[5] = {27, EXIT};
            for (int i = 0; i < ACTION_COUNT; ++i) {
                this->player.actions[i] = KEY_UP;
            }
        }
        void Sys_PlayerEvents::get_player_events(Registry &registry) {
            bool key_state;

            for (size_t i = 0; i < ACTION_COUNT; ++i) {
                key_state = this->_glib.isBeingPressed(this->bindings[i].key);
                KeyState &state = this->player.actions[this->bindings[i].action];

                    switch(state) {
                        case KEY_UP:
                        case KEY_RELEASED:
                            state = key_state ? KEY_PRESSED : KEY_UP;
                            break;

                        case KEY_DOWN:
                        case KEY_PRESSED:
                            state = key_state ? KEY_DOWN : KEY_RELEASED;
                            break;
                    }
            }
        }
    }
}