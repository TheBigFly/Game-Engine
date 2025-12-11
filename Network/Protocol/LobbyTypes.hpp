#ifndef LOBBY_TYPES_HPP
#define LOBBY_TYPES_HPP

#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <array>

namespace network {
    namespace lobby {

        enum class CommandType : uint8_t {
            CONNECT         = 0x01,
            LOBBY_LIST      = 0x02,
            CREATE_LOBBY    = 0x03,
            JOIN_LOBBY      = 0x04,
            GAME_START      = 0x05,
            GAME_END        = 0x06,
            LAUNCH_GAME     = 0x07,
            LEAVE_LOBBY     = 0x08
        };

        enum class ResponseStatus : uint8_t {
            KO = 0x00,
            OK = 0x01
        };

        enum class ServerStatus : uint8_t {
            WAITING = 0,
            RUNNING = 1
        };

        enum class GameResult : uint8_t {
            DEFEAT  = 0x00,
            VICTORY = 0x01
        };

        struct LobbyData {
            uint8_t serverId = 0;
            uint8_t status = 0; // network::lobby::ServerStatus
            char playerNames[4][32] = {{0}}; // 4 slots, 32 chars

            LobbyData() = default;

            void setPlayerName(int index, const std::string& name) {
                if (index >= 0 && index < 4) {
                    std::memset(playerNames[index], 0, 32);
                    std::strncpy(playerNames[index], name.c_str(), 31);
                }
            }
        };




    }
}

#endif