#ifndef LOBBY_TYPES_HPP
#define LOBBY_TYPES_HPP

#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace network {
namespace lobby {

enum class CommandType : uint8_t {
    CONNECT = 0x01,
    LOBBY_LIST = 0x02,
    CREATE_LOBBY = 0x03,
    JOIN_LOBBY = 0x04,
    GAME_START = 0x05,
    GAME_END = 0x06,
    LAUNCH_GAME = 0x07,
    LEAVE_LOBBY = 0x08,
    DELETE_LOBBY = 0x09,
    LOBBY_CHAT = 0x0A,
    CHANGE_MODE = 0x0B
};

enum class ResponseStatus : uint8_t { KO = 0x00, OK = 0x01 };

enum class ServerStatus : uint8_t { WAITING = 0, RUNNING = 1 };

enum class GameResult : uint8_t { DEFEAT = 0x00, VICTORY = 0x01 };

enum class GameMode : uint8_t { NORMAL = 0x00, ENDLESS = 0x01 };

struct LobbyData {
    uint8_t id = 0;
    uint8_t status = 0;
    uint8_t gameMode = 0; // 0 = NORMAL, 1 = ENDLESS
    char name[32] = {0};  // Lobby name
    char playerNames[4][32] = {{0}};

    LobbyData() = default;

    void setName(const std::string &lobbyName) {
        std::memset(name, 0, 32);
        std::strncpy(name, lobbyName.c_str(), 31);
    }

    std::string getName() const { return std::string(name); }

    void setPlayerName(int index, const std::string &playerName) {
        if (index >= 0 && index < 4) {
            std::memset(playerNames[index], 0, 32);
            std::strncpy(playerNames[index], playerName.c_str(), 31);
        }
    }

    void setGameMode(GameMode mode) { gameMode = static_cast<uint8_t>(mode); }

    GameMode getGameMode() const { return static_cast<GameMode>(gameMode); }
};

class Payload {
  public:
    std::vector<uint8_t> data;
    size_t readPos = 0;

    Payload() = default;
    explicit Payload(const std::vector<uint8_t> &rawData) : data(rawData), readPos(0) {}
    explicit Payload(CommandType cmd) { data.push_back(static_cast<uint8_t>(cmd)); }

    void writeU8(uint8_t value) { data.push_back(value); }

    void writeU16(uint16_t value) {
        // Little Endian
        data.push_back(static_cast<uint8_t>(value & 0xFF));
        data.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
    }

    void writeString(const std::string &str) {
        // Serializes as: [size (u8), chars...]
        // Note: Max size 255 chars due to uint8_t cast
        uint8_t size = static_cast<uint8_t>(str.size());
        data.push_back(size);
        const uint8_t *ptr = reinterpret_cast<const uint8_t *>(str.data());
        data.insert(data.end(), ptr, ptr + size);
    }

    void writeLobbyData(const LobbyData &lobby) {
        const uint8_t *ptr = reinterpret_cast<const uint8_t *>(&lobby);
        data.insert(data.end(), ptr, ptr + sizeof(LobbyData));
    }

    uint8_t readU8() {
        if (readPos + 1 > data.size())
            throw std::runtime_error("Payload underflow");
        return data[readPos++];
    }

    uint16_t readU16() {
        if (readPos + 2 > data.size())
            throw std::runtime_error("Payload underflow");
        uint16_t val = data[readPos] | (static_cast<uint16_t>(data[readPos + 1]) << 8);
        readPos += 2;
        return val;
    }

    std::string readString() {
        // Deserializes: [size (u8), chars...]
        uint8_t size = readU8();
        if (readPos + size > data.size()) {
            throw std::runtime_error("Payload underflow (string)");
        }

        std::string str(reinterpret_cast<const char *>(&data[readPos]), size);
        readPos += size;
        return str;
    }

    LobbyData readLobbyData() {
        if (readPos + sizeof(LobbyData) > data.size())
            throw std::runtime_error("Payload underflow (struct)");

        LobbyData lobby;
        std::memcpy(&lobby, &data[readPos], sizeof(LobbyData));
        readPos += sizeof(LobbyData);
        return lobby;
    }

    CommandType getCommand() {
        if (data.empty()) {
            throw std::runtime_error("Empty payload");
        }
        readPos = 1;
        return static_cast<CommandType>(data[0]);
    }
};

class ProtocolBuilder {
  public:
    // 1. Connect (Request)
    static Payload connect() { return Payload(CommandType::CONNECT); }
    // 1. Connect (Response)
    static Payload connectResponse(bool ok) {
        Payload p(CommandType::CONNECT);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        return p;
    }

    // 2. Lobby List (Response/Push)
    static Payload lobbyList(const std::vector<LobbyData> &lobbies) {
        Payload p(CommandType::LOBBY_LIST);
        p.writeU8(static_cast<uint8_t>(lobbies.size()));
        for (const auto &lobby : lobbies) {
            p.writeLobbyData(lobby);
        }
        return p;
    }

    // 3. Create Lobby (Request)
    static Payload createLobby(GameMode mode = GameMode::NORMAL,
                               const std::string &lobbyName = "") {
        Payload p(CommandType::CREATE_LOBBY);
        p.writeU8(static_cast<uint8_t>(mode));
        p.writeString(lobbyName);
        return p;
    }
    // 3. Create Lobby (Response)
    static Payload createLobbyResponse(bool ok, const LobbyData &lobby = {}) {
        Payload p(CommandType::CREATE_LOBBY);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        if (ok) {
            p.writeLobbyData(lobby);
        }
        return p;
    }

    // 4. Join Lobby (Request)
    static Payload joinLobby(uint8_t lobbyId, const std::string &playerName) {
        Payload p(CommandType::JOIN_LOBBY);
        p.writeU8(lobbyId);
        p.writeString(playerName);
        return p;
    }
    // 4. Join Lobby (Response)
    static Payload joinLobbyResponse(bool ok) {
        Payload p(CommandType::JOIN_LOBBY);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        return p;
    }

    // 5. Game Start (Push)
    static Payload gameStart(uint16_t udpPort, uint8_t levelId = 1) {
        Payload p(CommandType::GAME_START);
        p.writeU16(udpPort);
        p.writeU8(levelId);
        return p;
    }

    // 6. Game End (Push)
    static Payload gameEnd(GameResult result) {
        Payload p(CommandType::GAME_END);
        p.writeU8(static_cast<uint8_t>(result));
        return p;
    }

    // 7. Launch Game (Request)
    static Payload launchGame(uint8_t lobbyId, uint8_t levelId = 1) {
        Payload p(CommandType::LAUNCH_GAME);
        p.writeU8(lobbyId);
        p.writeU8(levelId);
        return p;
    }

    // 8. Leave Lobby (Request)
    static Payload leaveLobby(uint8_t lobbyId) {
        Payload p(CommandType::LEAVE_LOBBY);
        p.writeU8(lobbyId);
        return p;
    }
    // 8. Leave Lobby (Response)
    static Payload leaveLobbyResponse(bool ok) {
        Payload p(CommandType::LEAVE_LOBBY);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        return p;
    }

    // 9. Delete Lobby (Request)
    static Payload deleteLobby(uint8_t lobbyId) {
        Payload p(CommandType::DELETE_LOBBY);
        p.writeU8(lobbyId);
        return p;
    }
    // 9. Delete Lobby (Response)
    static Payload deleteLobbyResponse(bool ok) {
        Payload p(CommandType::DELETE_LOBBY);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        return p;
    }

    // 10. Send Chat (Client -> Server)
    static Payload sendChat(const std::string &message) {
        Payload p(CommandType::LOBBY_CHAT);
        p.writeString(message);
        return p;
    }

    // 10. Broadcast Chat (Server -> Client)
    static Payload broadcastChat(const std::string &senderName, const std::string &message) {
        Payload p(CommandType::LOBBY_CHAT);
        p.writeString(senderName);
        p.writeString(message);
        return p;
    }

    // 11. Change Mode (Request)
    static Payload changeMode(uint8_t lobbyId, GameMode mode) {
        Payload p(CommandType::CHANGE_MODE);
        p.writeU8(lobbyId);
        p.writeU8(static_cast<uint8_t>(mode));
        return p;
    }

    // 11. Change Mode (Response)
    static Payload changeModeResponse(bool ok) {
        Payload p(CommandType::CHANGE_MODE);
        p.writeU8(ok ? static_cast<uint8_t>(ResponseStatus::OK)
                     : static_cast<uint8_t>(ResponseStatus::KO));
        return p;
    }
};

class ProtocolReader {
  public:
    // 1. Connect Response [0x01, Status]
    static bool readConnectResponse(Payload &p) {
        uint8_t status = p.readU8();
        return status == static_cast<uint8_t>(ResponseStatus::OK);
    }

    // 2. Lobby List [0x02, Count, LobbyData...]
    static std::vector<LobbyData> readLobbyList(Payload &p) {
        std::vector<LobbyData> lobbies;
        uint8_t count = p.readU8();
        lobbies.reserve(count);
        for (int i = 0; i < count; ++i) {
            lobbies.push_back(p.readLobbyData());
        }
        return lobbies;
    }

    // 3. Create Lobby Response [0x03, Status, (LobbyData)]
    static std::pair<bool, LobbyData> readCreateLobbyResponse(Payload &p) {
        uint8_t status = p.readU8();
        bool ok = (status == static_cast<uint8_t>(ResponseStatus::OK));
        LobbyData data;
        if (ok) {
            data = p.readLobbyData();
        }
        return {ok, data};
    }

    // 4. Join Lobby Response [0x04, Status]
    static bool readJoinLobbyResponse(Payload &p) {
        uint8_t status = p.readU8();
        return status == static_cast<uint8_t>(ResponseStatus::OK);
    }

    // 5. Game Start [0x05, UDP Port, LevelId]
    struct GameStartData {
        uint16_t udpPort;
        uint8_t levelId;
    };
    static GameStartData readGameStart(Payload &p) {
        GameStartData data;
        data.udpPort = p.readU16();
        data.levelId = (p.data.size() > p.readPos) ? p.readU8() : 1;
        return data;
    }

    // 6. Game End [0x06, Result]
    static GameResult readGameEnd(Payload &p) {
        uint8_t res = p.readU8();
        return static_cast<GameResult>(res);
    }

    // 8. Leave Lobby Response [0x08, Status]
    static bool readLeaveLobbyResponse(Payload &p) {
        uint8_t status = p.readU8();
        return status == static_cast<uint8_t>(ResponseStatus::OK);
    }

    // 9. Delete Lobby Response [0x09, Status]
    static bool readDeleteLobbyResponse(Payload &p) {
        uint8_t status = p.readU8();
        return status == static_cast<uint8_t>(ResponseStatus::OK);
    }

    // 10. Read Chat Broadcast (Client side)
    static std::pair<std::string, std::string> readChatBroadcast(Payload &p) {
        std::string name = p.readString();
        std::string msg = p.readString();
        return {name, msg};
    }

    // 10. Read Chat Request (Server side)
    static std::string readChatRequest(Payload &p) { return p.readString(); }

    // 11. Read Change Mode Request (Server side)
    struct ChangeModeData {
        uint8_t lobbyId;
        GameMode mode;
    };
    static ChangeModeData readChangeModeRequest(Payload &p) {
        ChangeModeData data;
        data.lobbyId = p.readU8();
        data.mode = static_cast<GameMode>(p.readU8());
        return data;
    }

    // 11. Read Change Mode Response (Client side)
    static bool readChangeModeResponse(Payload &p) {
        uint8_t status = p.readU8();
        return status == static_cast<uint8_t>(ResponseStatus::OK);
    }
};

} // namespace lobby
} // namespace network

#endif