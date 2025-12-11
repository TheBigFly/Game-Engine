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


        class Packet {
        public:
            std::vector<uint8_t> data;
            size_t readPos = 0;

            Packet() = default;
            explicit Packet(const std::vector<uint8_t>& rawData) : data(rawData), readPos(0) {}
            explicit Packet(CommandType cmd) {
                data.push_back(static_cast<uint8_t>(cmd));
            }

            void writeU8(uint8_t value) {
                data.push_back(value);
            }

            void writeString(const std::string& str) {
                // Serializes as: [size, chars...]
                uint8_t size = static_cast<uint8_t>(str.size());
                data.push_back(size);
                const uint8_t* ptr = reinterpret_cast<const uint8_t*>(str.data());
                data.insert(data.end(), ptr, ptr + size);
            }

            void writeLobbyData(const LobbyData& lobby) {
                const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&lobby);
                data.insert(data.end(), ptr, ptr + sizeof(LobbyData));
            }

            uint8_t readU8() {
                if (readPos + 1 > data.size()) throw std::runtime_error("Packet underflow");
                return data[readPos++];
            }

            std::string readString() {
                // Deserializes: [size, chars...]
                uint8_t size = readU8();
                if (readPos + size > data.size()) {
                    throw std::runtime_error("Packet underflow (string)");
                }
                
                std::string str(reinterpret_cast<const char*>(&data[readPos]), size);
                readPos += size;
                return str;
            }

            LobbyData readLobbyData() {
                if (readPos + sizeof(LobbyData) > data.size()) throw std::runtime_error("Packet underflow (struct)");
                
                LobbyData lobby;
                std::memcpy(&lobby, &data[readPos], sizeof(LobbyData));
                readPos += sizeof(LobbyData);
                return lobby;
            }

            CommandType getCommand() {
                if (data.empty()) {
                    throw std::runtime_error("Empty packet");
                }
                readPos = 1; 
                return static_cast<CommandType>(data[0]);
            }
        };

        class ProtocolBuilder {
        public:
            // 1. Connect (Request)
            static Packet connect() {
                return Packet(CommandType::CONNECT);
            }
            // 1. Connect (Response)
            static Packet connectResponse(bool ok) {
                Packet p(CommandType::CONNECT);
                p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK) : static_cast<uint8_t>(ResponseStatus::KO));
                return p;
            }

            // 2. Lobby List (Response/Push)
            static Packet lobbyList(const std::vector<LobbyData>& lobbies) {
                Packet p(CommandType::LOBBY_LIST);
                p.writeU8(static_cast<uint8_t>(lobbies.size()));
                for (const auto& lobby : lobbies) {
                    p.writeLobbyData(lobby);
                }
                return p;
            }

            // 3. Create Lobby (Request)
            static Packet createLobby(const std::string& name) {
                Packet p(CommandType::CREATE_LOBBY);
                p.writeString(name); // [0x03, len, chars...]
                return p;
            }
            // 3. Create Lobby (Response)
            static Packet createLobbyResponse(bool ok, const LobbyData& lobby = {}) {
                Packet p(CommandType::CREATE_LOBBY);
                p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK) : static_cast<uint8_t>(ResponseStatus::KO));
                if (ok) {
                    p.writeLobbyData(lobby);
                }
                return p;
            }

            // 4. Join Lobby (Request)
            // Format: [0x04, lobby id, name size, name chars...]
            static Packet joinLobby(uint8_t lobbyId, const std::string& playerName) {
                Packet p(CommandType::JOIN_LOBBY);
                p.writeU8(lobbyId);
                p.writeString(playerName);
                return p;
            }
            
            // 4. Join Lobby (Response)
            static Packet joinLobbyResponse(bool ok) {
                Packet p(CommandType::JOIN_LOBBY);
                p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK) : static_cast<uint8_t>(ResponseStatus::KO));
                return p;
            }

            // 5. Game Start (Push)
            static Packet gameStart() {
                return Packet(CommandType::GAME_START);
            }

            // 6. Game End (Push)
            static Packet gameEnd(GameResult result) {
                Packet p(CommandType::GAME_END);
                p.writeU8(static_cast<uint8_t>(result));
                return p;
            }

            // 7. Launch Game (Request)
            static Packet launchGame(uint8_t lobbyId) {
                Packet p(CommandType::LAUNCH_GAME);
                p.writeU8(lobbyId);
                return p;
            }

            // 8. Leave Lobby (Request)
            static Packet leaveLobby(uint8_t lobbyId) {
                Packet p(CommandType::LEAVE_LOBBY);
                p.writeU8(lobbyId);
                return p;
            }
            // 8. Leave Lobby (Response)
            static Packet leaveLobbyResponse(bool ok) {
                Packet p(CommandType::LEAVE_LOBBY);
                p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK) : static_cast<uint8_t>(ResponseStatus::KO));
                return p;
            }
        };

    }
}

#endif