#ifndef LOBBY_TYPES_HPP
#define LOBBY_TYPES_HPP

#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <stdexcept>
#include <type_traits>

namespace network {
    namespace lobby {

        enum class LobbyCommand : uint8_t {
            CREATE_LOBBY    = 0x01,
            DELETE_LOBBY    = 0x02,
            JOIN_LOBBY      = 0x03,
            LEAVE_LOBBY     = 0x04,
            LIST_LOBBIES    = 0x05,
            SET_READY       = 0x06,
            START_GAME      = 0x07,
            CHAT_MESSAGE    = 0x08,

            LOBBY_CREATED   = 0x10,
            LOBBY_DELETED   = 0x11,
            LOBBY_JOINED    = 0x12,
            LOBBY_LEFT      = 0x13,
            LOBBY_LIST      = 0x14,
            LOBBY_UPDATE    = 0x15,
            PLAYER_JOINED   = 0x16,
            PLAYER_LEFT     = 0x17,
            PLAYER_READY    = 0x18,
            GAME_STARTING   = 0x19,
            CHAT_RECEIVED   = 0x1A,

            ERROR           = 0xF0
        };

        enum class LobbyError : uint8_t {
            NONE = 0,
            LOBBY_NOT_FOUND = 1,
            LOBBY_FULL = 2,
            ALREADY_IN_LOBBY = 3,
            NOT_IN_LOBBY = 4,
            NOT_HOST = 5,
            NOT_ENOUGH_PLAYERS = 6,
            PLAYERS_NOT_READY = 7,
            INVALID_NAME = 8,
            NAME_TAKEN = 9,
            SERVER_ERROR = 255
        };

        #pragma pack(push, 1)

        struct LobbyHeader {
            uint32_t magic = 0x4C4F4259;
            LobbyCommand command = LobbyCommand::ERROR;
            uint16_t payloadSize = 0;
        };

        struct LobbyInfo {
            uint32_t lobbyId = 0;
            char name[32] = {0};
            char hostName[32] = {0};
            uint8_t currentPlayers = 0;
            uint8_t maxPlayers = 4;
            bool inGame = false;

            LobbyInfo() = default;
            LobbyInfo(uint32_t id, const char* lobbyName, const char* host,
                      uint8_t current, uint8_t max, bool playing = false)
                : lobbyId(id), currentPlayers(current), maxPlayers(max), inGame(playing) {
                std::strncpy(name, lobbyName, 31);
                std::strncpy(hostName, host, 31);
            }
        };

        struct PlayerInfo {
            uint32_t playerId = 0;
            char name[32] = {0};
            bool isHost = false;
            bool isReady = false;

            PlayerInfo() = default;
            PlayerInfo(uint32_t id, const char* playerName, bool host = false, bool ready = false)
                : playerId(id), isHost(host), isReady(ready) {
                std::strncpy(name, playerName, 31);
            }
        };

        struct CreateLobbyRequest {
            char lobbyName[32] = {0};
            char playerName[32] = {0};
            uint8_t maxPlayers = 4;

            CreateLobbyRequest() = default;
            CreateLobbyRequest(const char* lobby, const char* player, uint8_t max = 4)
                : maxPlayers(max) {
                std::strncpy(lobbyName, lobby, 31);
                std::strncpy(playerName, player, 31);
            }
        };

        struct JoinLobbyRequest {
            uint32_t lobbyId = 0;
            char playerName[32] = {0};

            JoinLobbyRequest() = default;
            JoinLobbyRequest(uint32_t id, const char* player) : lobbyId(id) {
                std::strncpy(playerName, player, 31);
            }
        };

        struct LeaveLobbyRequest {
            uint32_t lobbyId = 0;

            LeaveLobbyRequest() = default;
            explicit LeaveLobbyRequest(uint32_t id) : lobbyId(id) {}
        };

        struct SetReadyRequest {
            bool ready = false;

            SetReadyRequest() = default;
            explicit SetReadyRequest(bool r) : ready(r) {}
        };

        struct StartGameRequest {
            uint32_t lobbyId = 0;

            StartGameRequest() = default;
            explicit StartGameRequest(uint32_t id) : lobbyId(id) {}
        };

        struct ChatMessageRequest {
            char message[128] = {0};

            ChatMessageRequest() = default;
            explicit ChatMessageRequest(const char* msg) {
                std::strncpy(message, msg, 127);
            }
        };

        struct LobbyCreatedResponse {
            uint32_t lobbyId = 0;
            uint32_t playerId = 0;

            LobbyCreatedResponse() = default;
            LobbyCreatedResponse(uint32_t lid, uint32_t pid) : lobbyId(lid), playerId(pid) {}
        };

        struct LobbyJoinedResponse {
            uint32_t lobbyId = 0;
            uint32_t playerId = 0;
            LobbyInfo lobbyInfo;
            uint8_t playerCount = 0;

            LobbyJoinedResponse() = default;
        };

        struct PlayerJoinedNotification {
            PlayerInfo player;

            PlayerJoinedNotification() = default;
            explicit PlayerJoinedNotification(const PlayerInfo& p) : player(p) {}
        };

        struct PlayerLeftNotification {
            uint32_t playerId = 0;

            PlayerLeftNotification() = default;
            explicit PlayerLeftNotification(uint32_t id) : playerId(id) {}
        };

        struct PlayerReadyNotification {
            uint32_t playerId = 0;
            bool ready = false;

            PlayerReadyNotification() = default;
            PlayerReadyNotification(uint32_t id, bool r) : playerId(id), ready(r) {}
        };

        struct GameStartingResponse {
            uint32_t lobbyId = 0;
            char serverIp[16] = {0};
            uint16_t serverPort = 0;
            uint32_t seed = 0;

            GameStartingResponse() = default;
            GameStartingResponse(uint32_t id, const char* ip, uint16_t port, uint32_t s = 0)
                : lobbyId(id), serverPort(port), seed(s) {
                std::strncpy(serverIp, ip, 15);
            }
        };

        struct LobbyListResponse {
            uint8_t lobbyCount = 0;

            LobbyListResponse() = default;
            explicit LobbyListResponse(uint8_t count) : lobbyCount(count) {}
        };

        struct ChatReceivedNotification {
            uint32_t senderId = 0;
            char senderName[32] = {0};
            char message[128] = {0};

            ChatReceivedNotification() = default;
            ChatReceivedNotification(uint32_t id, const char* name, const char* msg)
                : senderId(id) {
                std::strncpy(senderName, name, 31);
                std::strncpy(message, msg, 127);
            }
        };

        struct ErrorResponse {
            LobbyError errorCode = LobbyError::NONE;
            char message[64] = {0};

            ErrorResponse() = default;
            ErrorResponse(LobbyError code, const char* msg) : errorCode(code) {
                std::strncpy(message, msg, 63);
            }
        };

        #pragma pack(pop)

        class LobbyMessage {
        public:
            LobbyMessage() = default;

            explicit LobbyMessage(LobbyCommand cmd) {
                _header.command = cmd;
            }

            template<typename T>
            LobbyMessage& operator<<(const T& data) {
                static_assert(std::is_trivially_copyable_v<T>, "Type must be trivially copyable");
                size_t oldSize = _payload.size();
                _payload.resize(oldSize + sizeof(T));
                std::memcpy(_payload.data() + oldSize, &data, sizeof(T));
                _header.payloadSize = static_cast<uint16_t>(_payload.size());
                return *this;
            }

            template<typename T>
            LobbyMessage& operator>>(T& data) {
                static_assert(std::is_trivially_copyable_v<T>, "Type must be trivially copyable");
                if (_readPos + sizeof(T) > _payload.size()) {
                    throw std::runtime_error("LobbyMessage read overflow");
                }
                std::memcpy(&data, _payload.data() + _readPos, sizeof(T));
                _readPos += sizeof(T);
                return *this;
            }

            std::vector<uint8_t> serialize() const {
                std::vector<uint8_t> buffer(sizeof(LobbyHeader) + _payload.size());
                std::memcpy(buffer.data(), &_header, sizeof(LobbyHeader));
                if (!_payload.empty()) {
                    std::memcpy(buffer.data() + sizeof(LobbyHeader), _payload.data(), _payload.size());
                }
                return buffer;
            }

            static LobbyMessage deserialize(const std::vector<uint8_t>& buffer) {
                if (buffer.size() < sizeof(LobbyHeader)) {
                    throw std::runtime_error("Buffer too small for LobbyHeader");
                }

                LobbyMessage msg;
                std::memcpy(&msg._header, buffer.data(), sizeof(LobbyHeader));

                if (msg._header.magic != 0x4C4F4259) {
                    throw std::runtime_error("Invalid lobby message magic number");
                }

                size_t expectedSize = sizeof(LobbyHeader) + msg._header.payloadSize;
                if (buffer.size() < expectedSize) {
                    throw std::runtime_error("Buffer size mismatch");
                }

                if (msg._header.payloadSize > 0) {
                    msg._payload.resize(msg._header.payloadSize);
                    std::memcpy(msg._payload.data(),
                               buffer.data() + sizeof(LobbyHeader),
                               msg._header.payloadSize);
                }

                return msg;
            }

            LobbyCommand getCommand() const { return _header.command; }
            uint16_t getPayloadSize() const { return _header.payloadSize; }
            void resetRead() { _readPos = 0; }
            bool canRead(size_t bytes) const { return _readPos + bytes <= _payload.size(); }

        private:
            LobbyHeader _header;
            std::vector<uint8_t> _payload;
            size_t _readPos = 0;
        };

        class LobbyBuilder {
        public:

            static LobbyMessage createLobby(const std::string& lobbyName,
                                            const std::string& playerName,
                                            uint8_t maxPlayers = 4) {
                LobbyMessage msg(LobbyCommand::CREATE_LOBBY);
                msg << CreateLobbyRequest(lobbyName.c_str(), playerName.c_str(), maxPlayers);
                return msg;
            }

            static LobbyMessage joinLobby(uint32_t lobbyId, const std::string& playerName) {
                LobbyMessage msg(LobbyCommand::JOIN_LOBBY);
                msg << JoinLobbyRequest(lobbyId, playerName.c_str());
                return msg;
            }

            static LobbyMessage leaveLobby(uint32_t lobbyId) {
                LobbyMessage msg(LobbyCommand::LEAVE_LOBBY);
                msg << LeaveLobbyRequest(lobbyId);
                return msg;
            }

            static LobbyMessage listLobbies() {
                return LobbyMessage(LobbyCommand::LIST_LOBBIES);
            }

            static LobbyMessage setReady(bool ready) {
                LobbyMessage msg(LobbyCommand::SET_READY);
                msg << SetReadyRequest(ready);
                return msg;
            }

            static LobbyMessage startGame(uint32_t lobbyId) {
                LobbyMessage msg(LobbyCommand::START_GAME);
                msg << StartGameRequest(lobbyId);
                return msg;
            }

            static LobbyMessage chatMessage(const std::string& message) {
                LobbyMessage msg(LobbyCommand::CHAT_MESSAGE);
                msg << ChatMessageRequest(message.c_str());
                return msg;
            }

            static LobbyMessage lobbyCreated(uint32_t lobbyId, uint32_t playerId) {
                LobbyMessage msg(LobbyCommand::LOBBY_CREATED);
                msg << LobbyCreatedResponse(lobbyId, playerId);
                return msg;
            }

            static LobbyMessage lobbyJoined(uint32_t lobbyId, uint32_t playerId,
                                           const LobbyInfo& info,
                                           const std::vector<PlayerInfo>& players) {
                LobbyMessage msg(LobbyCommand::LOBBY_JOINED);
                LobbyJoinedResponse resp;
                resp.lobbyId = lobbyId;
                resp.playerId = playerId;
                resp.lobbyInfo = info;
                resp.playerCount = static_cast<uint8_t>(players.size());
                msg << resp;
                for (const auto& player : players) {
                    msg << player;
                }
                return msg;
            }

            static LobbyMessage playerJoined(const PlayerInfo& player) {
                LobbyMessage msg(LobbyCommand::PLAYER_JOINED);
                msg << PlayerJoinedNotification(player);
                return msg;
            }

            static LobbyMessage playerLeft(uint32_t playerId) {
                LobbyMessage msg(LobbyCommand::PLAYER_LEFT);
                msg << PlayerLeftNotification(playerId);
                return msg;
            }

            static LobbyMessage playerReady(uint32_t playerId, bool ready) {
                LobbyMessage msg(LobbyCommand::PLAYER_READY);
                msg << PlayerReadyNotification(playerId, ready);
                return msg;
            }

            static LobbyMessage lobbyList(const std::vector<LobbyInfo>& lobbies) {
                LobbyMessage msg(LobbyCommand::LOBBY_LIST);
                msg << LobbyListResponse(static_cast<uint8_t>(lobbies.size()));
                for (const auto& lobby : lobbies) {
                    msg << lobby;
                }
                return msg;
            }

            static LobbyMessage gameStarting(uint32_t lobbyId, const std::string& ip,
                                             uint16_t port, uint32_t seed = 0) {
                LobbyMessage msg(LobbyCommand::GAME_STARTING);
                msg << GameStartingResponse(lobbyId, ip.c_str(), port, seed);
                return msg;
            }

            static LobbyMessage chatReceived(uint32_t senderId, const std::string& senderName,
                                            const std::string& message) {
                LobbyMessage msg(LobbyCommand::CHAT_RECEIVED);
                msg << ChatReceivedNotification(senderId, senderName.c_str(), message.c_str());
                return msg;
            }

            static LobbyMessage error(LobbyError code, const std::string& message) {
                LobbyMessage msg(LobbyCommand::ERROR);
                msg << ErrorResponse(code, message.c_str());
                return msg;
            }
        };

    }
}

#endif