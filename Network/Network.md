# R-Type Network Module Documentation

## Table of Contents

1. [Overview](#overview)
2. [Architecture](#architecture)
3. [UDP Protocol (Gameplay)](#udp-protocol-gameplay)
   - [Interfaces](#udp-interfaces)
   - [Packet System](#packet-system)
   - [Payload Types](#payload-types)
   - [PacketBuilder](#packetbuilder)
4. [TCP Protocol (Lobby)](#tcp-protocol-lobby)
   - [Interfaces](#tcp-interfaces)
   - [Lobby Types](#lobby-types)
   - [LobbyBuilder](#lobbybuilder)
5. [Asio Implementation](#asio-implementation)
6. [ECS Integration](#ecs-integration)
   - [GameServer](#gameserver)
   - [GameClient](#gameclient)
   - [NetworkId Component](#networkid-component)
   - [Data Conversion](#data-conversion)
7. [Lobby System](#lobby-system)
   - [LobbyServer](#lobbyserver)
   - [LobbyClient](#lobbyclient)
8. [Usage Examples](#usage-examples)
9. [Message Flow Diagrams](#message-flow-diagrams)
10. [Error Handling](#error-handling)

---

## Overview

The R-Type Network module provides a complete networking solution for multiplayer gameplay, featuring:

- **UDP Protocol**: Fast, unreliable communication for real-time gameplay (positions, inputs, spawns)
- **TCP Protocol**: Reliable communication for lobby management (create/join lobbies, ready status, game start)
- **Clean Separation**: Network library is completely independent from ECS
- **Factory Pattern**: Easy switching between implementations (Asio, mock for testing)

### Key Design Principles

| Principle | Description |
|-----------|-------------|
| **Interface-based** | All network operations go through interfaces (`IClient`, `IServer`, `ITcpClient`, `ITcpServer`) |
| **No Asio leakage** | Game code never includes `<asio.hpp>` directly |
| **ECS independence** | Network module knows nothing about ECS components |
| **Conversion layer** | `GameServer`/`GameClient` handle ECS ↔ Network conversion |

---

## Architecture
```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              GAME LAYER                                     │
│  ┌─────────────────────────┐          ┌─────────────────────────┐          │
│  │      GameServer         │          │      GameClient         │          │
│  │  (ECS ↔ Network)        │          │  (Network ↔ ECS)        │          │
│  │  - spawnNetworkEntity() │          │  - handleEntitySpawn()  │          │
│  │  - syncPositions()      │          │  - handleEntityPosition()│         │
│  │  - handlePlayerInput()  │          │  - sendInput()          │          │
│  └───────────┬─────────────┘          └───────────┬─────────────┘          │
│              │                                    │                         │
│              │ uses                               │ uses                    │
│              ▼                                    ▼                         │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                        NETWORK INTERFACES                            │   │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  ┌──────────┐ │   │
│  │  │   IServer    │  │   IClient    │  │ ITcpServer   │  │ITcpClient│ │   │
│  │  │    (UDP)     │  │    (UDP)     │  │   (TCP)      │  │  (TCP)   │ │   │
│  │  └──────────────┘  └──────────────┘  └──────────────┘  └──────────┘ │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    │ implemented by                         │
│                                    ▼                                        │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                        ASIO IMPLEMENTATION                           │   │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  ┌──────────┐ │   │
│  │  │  AsioServer  │  │  AsioClient  │  │AsioTcpServer │  │AsioTcp   │ │   │
│  │  │              │  │              │  │              │  │Client    │ │   │
│  │  └──────────────┘  └──────────────┘  └──────────────┘  └──────────┘ │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│                              ECS LAYER                                      │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                           Components                                 │   │
│  │  Position │ Velocity │ Health │ NetworkId │ Drawable │ Destructible │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
│  ECS knows NOTHING about Network                                        │
│  Network knows NOTHING about ECS                                        │
└─────────────────────────────────────────────────────────────────────────────┘
```

### File Structure
```
Network/
├── Interface/
│   ├── IClient.hpp          # UDP client interface
│   ├── IServer.hpp          # UDP server interface
│   ├── ITcpClient.hpp       # TCP client interface
│   ├── ITcpServer.hpp       # TCP server interface
│   └── NetworkFactory.hpp   # Abstract factory
│
├── Protocol/
│   ├── Packet.hpp           # UDP packet class
│   ├── PacketType.hpp       # UDP packet type enum
│   ├── PayloadTypes.hpp     # UDP payload structures
│   ├── PacketBuilder.hpp    # UDP packet builder helper
│   └── LobbyTypes.hpp       # TCP lobby messages + builder
│
└── Asio/
    ├── AsioClient.hpp/cpp   # UDP client implementation
    ├── AsioServer.hpp/cpp   # UDP server implementation
    ├── AsioTcpClient.hpp/cpp# TCP client implementation
    ├── AsioTcpServer.hpp/cpp# TCP server implementation
    └── AsioNetworkFactory.hpp # Concrete factory

Server/
├── GameServer.hpp/cpp       # UDP gameplay server + ECS
└── LobbyServer.hpp          # TCP lobby server

Client/
├── GameClient.hpp/cpp       # UDP gameplay client + ECS
└── LobbyClient.hpp          # TCP lobby client
```

---

## UDP Protocol (Gameplay)

UDP is used for real-time gameplay communication where speed is more important than reliability.

### UDP Interfaces

#### IClient (Client Interface)
```cpp
namespace network {

    class IClient {
    public:
        virtual ~IClient() = default;

        // Connection
        virtual bool connect(const std::string& host, uint16_t port) = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        // Communication
        virtual void send(const Packet& packet) = 0;
        virtual void poll() = 0;

        // Statistics
        virtual uint32_t getPing() const = 0;

        // Callbacks
        virtual void onReceive(std::function<void(const Packet&)> callback) = 0;
        virtual void onConnect(std::function<void()> callback) = 0;
        virtual void onDisconnect(std::function<void()> callback) = 0;
        virtual void onError(std::function<void(const std::string&)> callback) = 0;
    };

    using IClientPtr = std::unique_ptr<IClient>;
}
```

#### IServer (Server Interface)
```cpp
namespace network {

    using ClientId = uint32_t;

    class IServer {
    public:
        virtual ~IServer() = default;

        // Server control
        virtual bool start(uint16_t port) = 0;
        virtual void stop() = 0;
        virtual bool isRunning() const = 0;

        // Communication
        virtual void send(ClientId client, const Packet& packet) = 0;
        virtual void broadcast(const Packet& packet) = 0;
        virtual void broadcastExcept(ClientId excluded, const Packet& packet) = 0;

        // Client management
        virtual void kick(ClientId client) = 0;
        virtual bool isClientConnected(ClientId client) const = 0;
        virtual std::vector<ClientId> getConnectedClients() const = 0;
        virtual size_t getClientCount() const = 0;

        // Game loop
        virtual void poll() = 0;

        // Callbacks
        virtual void onReceive(std::function<void(ClientId, const Packet&)> callback) = 0;
        virtual void onConnect(std::function<void(ClientId)> callback) = 0;
        virtual void onDisconnect(std::function<void(ClientId)> callback) = 0;
        virtual void onError(std::function<void(const std::string&)> callback) = 0;
    };

    using IServerPtr = std::unique_ptr<IServer>;
}
```

### Packet System

#### Packet Structure
```
┌──────────────────────────────────────────────────────────────┐
│                        PACKET (UDP)                          │
├──────────────────────────────────────────────────────────────┤
│  Header (12 bytes)                                           │
│  ┌────────────┬────────────┬────────────┬──────────────────┐│
│  │   Magic    │   Type     │  Sequence  │    Timestamp     ││
│  │  4 bytes   │  1 byte    │  2 bytes   │     4 bytes      ││
│  │ 0x52545950 │ PacketType │  uint16_t  │     uint32_t     ││
│  └────────────┴────────────┴────────────┴──────────────────┘│
├──────────────────────────────────────────────────────────────┤
│  Payload (variable size)                                     │
│  ┌──────────────────────────────────────────────────────────┐│
│  │              Payload Data (0-1024 bytes)                 ││
│  └──────────────────────────────────────────────────────────┘│
└──────────────────────────────────────────────────────────────┘
```

#### PacketType Enum
```cpp
enum class PacketType : uint8_t {
    // Connection
    CONNECT         = 0x01,  // Client requests connection
    CONNECT_ACK     = 0x02,  // Server acknowledges connection
    DISCONNECT      = 0x03,  // Client/Server disconnect notification

    // Player actions
    PLAYER_INPUT    = 0x10,  // Client sends input state
    PLAYER_POSITION = 0x11,  // Server sends player position
    PLAYER_SHOOT    = 0x12,  // Player fires weapon
    PLAYER_DEATH    = 0x13,  // Player died
    PLAYER_RESPAWN  = 0x14,  // Player respawned

    // Entity management
    ENTITY_SPAWN    = 0x20,  // New entity created
    ENTITY_DESTROY  = 0x21,  // Entity destroyed
    ENTITY_POSITION = 0x22,  // Entity position update
    ENTITY_HEALTH   = 0x23,  // Entity health update

    // Game state
    GAME_START      = 0x30,  // Game is starting
    GAME_END        = 0x31,  // Game ended
    SCORE_UPDATE    = 0x32,  // Score changed

    // Utility
    PING            = 0xF0,  // Latency measurement request
    PONG            = 0xF1,  // Latency measurement response
};
```

### Payload Types

All payloads are packed structures (no padding) for network transmission.
```cpp
namespace network {
    namespace payload {

        #pragma pack(push, 1)

        // === Connection ===

        struct Connect {
            char playerName[32] = {0};
        };

        struct ConnectAck {
            uint32_t clientId = 0;
            uint32_t tickRate = 60;
        };

        struct Disconnect {
            uint32_t clientId = 0;
            uint8_t reason = 0;  // 0=normal, 1=kicked, 2=timeout
        };

        // === Player Actions ===

        struct PlayerInput {
            uint32_t playerId = 0;
            int8_t moveX = 0;      // -1 (left), 0 (none), 1 (right)
            int8_t moveY = 0;      // -1 (up), 0 (none), 1 (down)
            bool shoot = false;
            uint32_t sequence = 0; // For input reconciliation
        };

        struct PlayerPosition {
            uint32_t playerId = 0;
            float x = 0;
            float y = 0;
            float velocityX = 0;
            float velocityY = 0;
        };

        // === Entity Types ===

        enum class EntityType : uint8_t {
            PLAYER          = 0,
            PLAYER_MISSILE  = 1,
            PLAYER_LASER    = 2,
            ENEMY_BASIC     = 10,
            ENEMY_FAST      = 11,
            ENEMY_TANK      = 12,
            ENEMY_SHOOTER   = 13,
            ENEMY_BOSS      = 14,
            ENEMY_MISSILE   = 20,
            POWERUP_WEAPON  = 30,
            POWERUP_HEALTH  = 31,
            POWERUP_SHIELD  = 32,
        };

        struct EntitySpawn {
            uint32_t entityId = 0;
            EntityType type = EntityType::PLAYER;
            float x = 0;
            float y = 0;
            float velocityX = 0;
            float velocityY = 0;
            int32_t health = 100;
        };

        struct EntityDestroy {
            uint32_t entityId = 0;
        };

        struct EntityPosition {
            uint32_t entityId = 0;
            float x = 0;
            float y = 0;
            float velocityX = 0;
            float velocityY = 0;
        };

        struct EntityHealth {
            uint32_t entityId = 0;
            int32_t currentHealth = 0;
            int32_t maxHealth = 100;
        };

        // === Game State ===

        struct GameStart {
            uint8_t levelId = 0;
            uint8_t maxPlayers = 4;
            uint8_t currentPlayers = 0;
            uint32_t seed = 0;
        };

        struct GameEnd {
            bool victory = false;
            uint32_t finalScore = 0;
            uint32_t timePlayed = 0;
        };

        struct ScoreUpdate {
            uint32_t playerId = 0;
            uint32_t score = 0;
        };

        // === Utility ===

        struct Ping {
            uint32_t timestamp = 0;
        };

        struct Pong {
            uint32_t originalTimestamp = 0;
            uint32_t serverTimestamp = 0;
        };

        #pragma pack(pop)
    }
}
```

### PacketBuilder

Helper class to create packets easily:
```cpp
namespace network {

    class PacketBuilder {
    public:
        // Connection
        static Packet connect(const std::string& playerName);
        static Packet connectAck(uint32_t clientId, uint32_t tickRate = 60);
        static Packet disconnect(uint32_t clientId, uint8_t reason = 0);

        // Player
        static Packet playerInput(uint32_t playerId, int8_t moveX, int8_t moveY,
                                   bool shoot, uint32_t sequence);
        static Packet playerPosition(uint32_t playerId, float x, float y,
                                      float vx = 0, float vy = 0);
        static Packet playerShoot(uint32_t playerId, float originX, float originY,
                                   float dirX = 1, float dirY = 0, uint8_t weaponType = 0);
        static Packet playerDeath(uint32_t playerId, uint32_t killedBy = 0);
        static Packet playerRespawn(uint32_t playerId, float x, float y, int32_t health = 100);

        // Entity
        static Packet entitySpawn(uint32_t entityId, payload::EntityType type,
                                   float x, float y, float vx = 0, float vy = 0,
                                   int32_t health = 100);
        static Packet entityDestroy(uint32_t entityId);
        static Packet entityPosition(uint32_t entityId, float x, float y,
                                      float vx = 0, float vy = 0);
        static Packet entityHealth(uint32_t entityId, int32_t current, int32_t max = 100);

        // Game state
        static Packet gameStart(uint8_t levelId, uint8_t maxPlayers,
                                 uint8_t currentPlayers, uint32_t seed = 0);
        static Packet gameEnd(bool victory, uint32_t finalScore, uint32_t timePlayed = 0);
        static Packet scoreUpdate(uint32_t playerId, uint32_t score);

        // Utility
        static Packet ping(uint32_t timestamp);
        static Packet pong(uint32_t originalTimestamp, uint32_t serverTimestamp);
    };
}
```

**Usage Example:**
```cpp
// Create a packet
auto packet = PacketBuilder::entitySpawn(42, EntityType::ENEMY_BASIC, 100.0f, 200.0f);

// Send it
server->broadcast(packet);

// Or for specific client
server->send(clientId, packet);
```

---

## TCP Protocol (Lobby)

TCP is used for reliable lobby management where every message must be delivered.

### TCP Interfaces

#### ITcpClient
```cpp
namespace network {

    class ITcpClient {
    public:
        using ReceiveCallback = std::function<void(const std::vector<uint8_t>&)>;
        using ConnectCallback = std::function<void()>;
        using DisconnectCallback = std::function<void()>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~ITcpClient() = default;

        virtual bool connect(const std::string& host, uint16_t port) = 0;
        virtual void disconnect() = 0;
        virtual bool isConnected() const = 0;

        virtual void send(const std::vector<uint8_t>& data) = 0;
        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;
    };

    using ITcpClientPtr = std::unique_ptr<ITcpClient>;
}
```

#### ITcpServer
```cpp
namespace network {

    using TcpClientId = uint32_t;

    class ITcpServer {
    public:
        using ReceiveCallback = std::function<void(TcpClientId, const std::vector<uint8_t>&)>;
        using ConnectCallback = std::function<void(TcpClientId)>;
        using DisconnectCallback = std::function<void(TcpClientId)>;
        using ErrorCallback = std::function<void(const std::string&)>;

        virtual ~ITcpServer() = default;

        virtual bool start(uint16_t port) = 0;
        virtual void stop() = 0;
        virtual bool isRunning() const = 0;

        virtual void send(TcpClientId client, const std::vector<uint8_t>& data) = 0;
        virtual void broadcast(const std::vector<uint8_t>& data) = 0;
        virtual void broadcastExcept(TcpClientId excluded, const std::vector<uint8_t>& data) = 0;

        virtual void kick(TcpClientId client) = 0;
        virtual bool isClientConnected(TcpClientId client) const = 0;
        virtual std::vector<TcpClientId> getConnectedClients() const = 0;
        virtual size_t getClientCount() const = 0;

        virtual void poll() = 0;

        virtual void onReceive(ReceiveCallback callback) = 0;
        virtual void onConnect(ConnectCallback callback) = 0;
        virtual void onDisconnect(DisconnectCallback callback) = 0;
        virtual void onError(ErrorCallback callback) = 0;
    };

    using ITcpServerPtr = std::unique_ptr<ITcpServer>;
}
```

### Lobby Types

#### LobbyCommand Enum
```cpp
enum class LobbyCommand : uint8_t {
    // Client → Server
    CREATE_LOBBY    = 0x01,  // Create a new lobby
    DELETE_LOBBY    = 0x02,  // Delete lobby (host only)
    JOIN_LOBBY      = 0x03,  // Join existing lobby
    LEAVE_LOBBY     = 0x04,  // Leave current lobby
    LIST_LOBBIES    = 0x05,  // Request lobby list
    SET_READY       = 0x06,  // Set ready status
    START_GAME      = 0x07,  // Start game (host only)
    CHAT_MESSAGE    = 0x08,  // Send chat message

    // Server → Client
    LOBBY_CREATED   = 0x10,  // Lobby created successfully
    LOBBY_DELETED   = 0x11,  // Lobby was deleted
    LOBBY_JOINED    = 0x12,  // Joined lobby successfully
    LOBBY_LEFT      = 0x13,  // Left lobby successfully
    LOBBY_LIST      = 0x14,  // List of available lobbies
    LOBBY_UPDATE    = 0x15,  // Lobby state changed
    PLAYER_JOINED   = 0x16,  // New player joined lobby
    PLAYER_LEFT     = 0x17,  // Player left lobby
    PLAYER_READY    = 0x18,  // Player ready status changed
    GAME_STARTING   = 0x19,  // Game is starting (includes server info)
    CHAT_RECEIVED   = 0x1A,  // Chat message received

    ERROR           = 0xF0,  // Error occurred
};
```

#### LobbyError Enum
```cpp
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
    SERVER_ERROR = 255,
};
```

#### Message Structures
```cpp
namespace network {
    namespace lobby {

        #pragma pack(push, 1)

        struct LobbyHeader {
            uint32_t magic = 0x4C4F4259;  // "LOBY"
            LobbyCommand command;
            uint16_t payloadSize;
        };

        struct LobbyInfo {
            uint32_t lobbyId;
            char name[32];
            char hostName[32];
            uint8_t currentPlayers;
            uint8_t maxPlayers;
            bool inGame;
        };

        struct PlayerInfo {
            uint32_t playerId;
            char name[32];
            bool isHost;
            bool isReady;
        };

        // Client → Server
        struct CreateLobbyRequest {
            char lobbyName[32];
            char playerName[32];
            uint8_t maxPlayers;
        };

        struct JoinLobbyRequest {
            uint32_t lobbyId;
            char playerName[32];
        };

        struct SetReadyRequest {
            bool ready;
        };

        // Server → Client
        struct LobbyCreatedResponse {
            uint32_t lobbyId;
            uint32_t playerId;
        };

        struct GameStartingResponse {
            uint32_t lobbyId;
            char serverIp[16];
            uint16_t serverPort;
            uint32_t seed;
        };

        struct ErrorResponse {
            LobbyError errorCode;
            char message[64];
        };

        #pragma pack(pop)
    }
}
```

### LobbyBuilder
```cpp
namespace network {
    namespace lobby {

        class LobbyBuilder {
        public:
            // Client → Server
            static LobbyMessage createLobby(const std::string& lobbyName,
                                            const std::string& playerName,
                                            uint8_t maxPlayers = 4);
            static LobbyMessage joinLobby(uint32_t lobbyId, const std::string& playerName);
            static LobbyMessage leaveLobby(uint32_t lobbyId);
            static LobbyMessage listLobbies();
            static LobbyMessage setReady(bool ready);
            static LobbyMessage startGame(uint32_t lobbyId);
            static LobbyMessage chatMessage(const std::string& message);

            // Server → Client
            static LobbyMessage lobbyCreated(uint32_t lobbyId, uint32_t playerId);
            static LobbyMessage lobbyJoined(uint32_t lobbyId, uint32_t playerId,
                                           const LobbyInfo& info,
                                           const std::vector<PlayerInfo>& players);
            static LobbyMessage playerJoined(const PlayerInfo& player);
            static LobbyMessage playerLeft(uint32_t playerId);
            static LobbyMessage playerReady(uint32_t playerId, bool ready);
            static LobbyMessage lobbyList(const std::vector<LobbyInfo>& lobbies);
            static LobbyMessage gameStarting(uint32_t lobbyId, const std::string& ip,
                                             uint16_t port, uint32_t seed = 0);
            static LobbyMessage chatReceived(uint32_t senderId, const std::string& name,
                                            const std::string& message);
            static LobbyMessage error(LobbyError code, const std::string& message);
        };
    }
}
```

**Usage Example:**
```cpp
// Client creates a lobby
auto msg = LobbyBuilder::createLobby("My Lobby", "Player1", 4);
tcpClient->send(msg.serialize());

// Server responds
auto response = LobbyBuilder::lobbyCreated(lobbyId, playerId);
tcpServer->send(clientId, response.serialize());
```

---

## Asio Implementation

The Asio implementation provides concrete classes using the Asio library.

### AsioNetworkFactory
```cpp
namespace network {

    class AsioNetworkFactory : public INetworkFactory {
    public:
        // UDP (gameplay)
        IClientPtr createClient() override {
            return std::make_unique<AsioClient>();
        }

        IServerPtr createServer() override {
            return std::make_unique<AsioServer>();
        }

        // TCP (lobby)
        ITcpClientPtr createTcpClient() {
            return std::make_unique<AsioTcpClient>();
        }

        ITcpServerPtr createTcpServer() {
            return std::make_unique<AsioTcpServer>();
        }
    };
}
```

### TCP Message Format

TCP messages are prefixed with a 4-byte size header:
```
┌──────────────────────────────────────────┐
│           TCP MESSAGE FORMAT             │
├──────────────────────────────────────────┤
│  Size Prefix (4 bytes, little-endian)    │
│  ┌──────────────────────────────────────┐│
│  │     uint32_t payload_size            ││
│  └──────────────────────────────────────┘│
├──────────────────────────────────────────┤
│  Payload (variable size)                 │
│  ┌──────────────────────────────────────┐│
│  │        LobbyMessage data             ││
│  └──────────────────────────────────────┘│
└──────────────────────────────────────────┘
```

---

## ECS Integration

The `GameServer` and `GameClient` classes handle the conversion between ECS components and network payloads.

### Why Separate ECS and Network?

| Issue | Explanation |
|-------|-------------|
| **Coupling** | Changing ECS would break Network |
| **Reusability** | Network can be used in other projects |
| **Data mismatch** | ECS has internal fields not needed on network |
| **ID mapping** | Entity IDs differ between server and clients |

### GameServer

The `GameServer` wraps `IServer` and integrates with the ECS Registry.
```cpp
class GameServer {
public:
    GameServer(network::INetworkFactory& factory);

    // Server control
    bool start(uint16_t port);
    void stop();
    bool isRunning() const;

    // Game loop - call every frame
    void update(float deltaTime);

    // Entity management
    uint32_t spawnNetworkEntity(float x, float y, EntityType type,
                                 float vx = 0, float vy = 0, int32_t health = 100);
    void destroyNetworkEntity(uint32_t networkId);

    Registry& getRegistry();

private:
    // Network → ECS
    void handlePlayerInput(ClientId clientId, Packet packet);

    // ECS → Network
    void syncPositionsToClients();
    void syncHealthToClients(uint32_t networkId);

    // Mapping
    std::unordered_map<uint32_t, size_t> _networkToEntity;
    std::unordered_map<ClientId, uint32_t> _playerNetworkIds;
};
```

#### Server Data Flow
```
┌─────────────────────────────────────────────────────────────────────┐
│                         GAME SERVER                                 │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  RECEIVE (Network → ECS)                                            │
│  ┌─────────────────────────────────────────────────────────────┐   │
│  │  1. Network receives PLAYER_INPUT packet                     │   │
│  │  2. Extract PlayerInput payload                              │   │
│  │  3. Find entity by NetworkId                                 │   │
│  │  4. Update Velocity component                                │   │
│  │                                                              │   │
│  │  PlayerInput.moveX → Velocity.x * PLAYER_SPEED              │   │
│  │  PlayerInput.moveY → Velocity.y * PLAYER_SPEED              │   │
│  └─────────────────────────────────────────────────────────────┘   │
│                                                                     │
│  SEND (ECS → Network)                                               │
│  ┌─────────────────────────────────────────────────────────────┐   │
│  │  1. Iterate entities with Position + NetworkId              │   │
│  │  2. Read Position and Velocity components                    │   │
│  │  3. Create EntityPosition packet                             │   │
│  │  4. Broadcast to all clients                                 │   │
│  │                                                              │   │
│  │  Position.x → EntityPosition.x                              │   │
│  │  Position.y → EntityPosition.y                              │   │
│  │  Velocity.x → EntityPosition.velocityX                      │   │
│  │  Velocity.y → EntityPosition.velocityY                      │   │
│  └─────────────────────────────────────────────────────────────┘   │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

### GameClient

The `GameClient` wraps `IClient` and manages local ECS entities.
```cpp
class GameClient {
public:
    GameClient(network::INetworkFactory& factory);

    // Connection
    bool connect(const std::string& host, uint16_t port);
    void disconnect();
    bool isConnected() const;

    // Game loop - call every frame
    void update(float deltaTime);

    // Input
    void setInput(const InputState& input);

    // Callbacks
    void onEntitySpawn(EntitySpawnCallback cb);
    void onEntityDestroy(EntityDestroyCallback cb);
    void onGameEnd(GameEndCallback cb);

    Registry& getRegistry();
    uint32_t getMyNetworkId() const;

private:
    // Network → ECS
    void handleEntitySpawn(Packet packet);
    void handleEntityPosition(Packet packet);
    void handleEntityHealth(Packet packet);
    void handleEntityDestroy(Packet packet);

    // Input → Network
    void sendInput();

    std::unordered_map<uint32_t, size_t> _networkToEntity;
};
```

#### Client Data Flow
```
┌─────────────────────────────────────────────────────────────────────┐
│                         GAME CLIENT                                 │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  RECEIVE (Network → ECS)                                            │
│  ┌─────────────────────────────────────────────────────────────┐   │
│  │  ENTITY_SPAWN:                                               │   │
│  │    1. Create new entity in Registry                          │   │
│  │    2. Add Position, Velocity, Health, NetworkId components   │   │
│  │    3. Add Drawable based on EntityType                       │   │
│  │    4. Store mapping: networkId → localEntity                 │   │
│  │                                                              │   │
│  │  ENTITY_POSITION:                                            │   │
│  │    1. Find entity by NetworkId                               │   │
│  │    2. Update Position.x, Position.y                          │   │
│  │    3. Update Velocity.x, Velocity.y                          │   │
│  │                                                              │   │
│  │  ENTITY_DESTROY:                                             │   │
│  │    1. Find entity by NetworkId                               │   │
│  │    2. Kill entity in Registry                                │   │
│  │    3. Remove from mapping                                    │   │
│  └─────────────────────────────────────────────────────────────┘   │
│                                                                     │
│  SEND (Input → Network)                                             │
│  ┌─────────────────────────────────────────────────────────────┐   │
│  │  1. Read keyboard state                                      │   │
│  │  2. Calculate moveX, moveY                                   │   │
│  │  3. Create PLAYER_INPUT packet                               │   │
│  │  4. Send to server                                           │   │
│  │                                                              │   │
│  │  keyboard.right - keyboard.left → PlayerInput.moveX         │   │
│  │  keyboard.down - keyboard.up → PlayerInput.moveY            │   │
│  │  keyboard.space → PlayerInput.shoot                         │   │
│  └─────────────────────────────────────────────────────────────┘   │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

### NetworkId Component

The `NetworkId` component bridges local entity IDs and network entity IDs.
```cpp
namespace ecs {
    namespace component {

        struct NetworkId {
            uint32_t id;

            NetworkId(uint32_t _id = 0) : id(_id) {}
        };
    }
}
```

#### Why NetworkId is Necessary

Entity IDs are different on each machine:
```
SERVER                          CLIENT 1                    CLIENT 2
┌─────────────────┐            ┌─────────────────┐         ┌─────────────────┐
│ Entity 0: Player1│            │ Entity 0: Background│     │ Entity 0: UI    │
│ Entity 1: Player2│            │ Entity 1: Player1   │     │ Entity 1: Background│
│ Entity 2: Enemy  │            │ Entity 2: Player2   │     │ Entity 2: Player1│
│ Entity 3: Missile│            │ Entity 3: UI        │     │ Entity 3: Player2│
└─────────────────┘            │ Entity 4: Enemy     │     │ Entity 4: Enemy  │
                               │ Entity 5: Missile   │     │ Entity 5: Missile│
                               └─────────────────┘         └─────────────────┘

NETWORK IDs (shared):
  NetworkId 1 = Player1 (Server entity 0, Client1 entity 1, Client2 entity 2)
  NetworkId 2 = Player2 (Server entity 1, Client1 entity 2, Client2 entity 3)
  NetworkId 3 = Enemy   (Server entity 2, Client1 entity 4, Client2 entity 4)
  NetworkId 4 = Missile (Server entity 3, Client1 entity 5, Client2 entity 5)
```

### Data Conversion

#### Conversion Table

| Direction | Source | Destination | Location |
|-----------|--------|-------------|----------|
| Network → ECS | `EntitySpawn` | `Position`, `Velocity`, `Health`, `NetworkId` | `GameClient::handleEntitySpawn()` |
| Network → ECS | `EntityPosition` | `Position`, `Velocity` | `GameClient::handleEntityPosition()` |
| Network → ECS | `EntityHealth` | `Health` | `GameClient::handleEntityHealth()` |
| Network → ECS | `PlayerInput` | `Velocity` | `GameServer::handlePlayerInput()` |
| ECS → Network | `Position`, `Velocity` | `EntityPosition` | `GameServer::syncPositionsToClients()` |
| ECS → Network | `Health` | `EntityHealth` | `GameServer::syncHealthToClients()` |
| Input → Network | `InputState` | `PlayerInput` | `GameClient::sendInput()` |

#### Code Examples

**Server: PlayerInput → Velocity (Network → ECS)**
```cpp
void GameServer::handlePlayerInput(ClientId clientId, Packet packet) {
    network::payload::PlayerInput input;
    packet >> input;

    uint32_t netId = getPlayerNetworkId(clientId);
    size_t entity = findEntityByNetworkId(netId);

    // CONVERSION: Network → ECS
    auto& velocities = _registry.get_components<ecs::component::Velocity>();
    if (velocities[entity].has_value()) {
        velocities[entity]->x = static_cast<float>(input.moveX) * PLAYER_SPEED;
        velocities[entity]->y = static_cast<float>(input.moveY) * PLAYER_SPEED;
    }
}
```

**Server: Position + Velocity → EntityPosition (ECS → Network)**
```cpp
void GameServer::syncPositionsToClients() {
    auto& positions = _registry.get_components<ecs::component::Position>();
    auto& velocities = _registry.get_components<ecs::component::Velocity>();

    for (const auto& [netId, entity] : _networkToEntity) {
        if (!positions[entity].has_value()) continue;

        float vx = 0, vy = 0;
        if (velocities[entity].has_value()) {
            vx = velocities[entity]->x;
            vy = velocities[entity]->y;
        }

        // CONVERSION: ECS → Network
        auto packet = network::PacketBuilder::entityPosition(
            netId,
            positions[entity]->x,
            positions[entity]->y,
            vx,
            vy
        );

        _network->broadcast(packet);
    }
}
```

**Client: EntitySpawn → Components (Network → ECS)**
```cpp
void GameClient::handleEntitySpawn(Packet packet) {
    network::payload::EntitySpawn data;
    packet >> data;

    size_t entity = _registry.spawn_entity();

    // CONVERSION: Network → ECS
    _registry.add_component(entity, ecs::component::Position{data.x, data.y});
    _registry.add_component(entity, ecs::component::Velocity{data.velocityX, data.velocityY});
    _registry.add_component(entity, ecs::component::Health{data.health, data.health});
    _registry.add_component(entity, ecs::component::NetworkId{data.entityId});

    _networkToEntity[data.entityId] = entity;
}
```

**Client: InputState → PlayerInput (Input → Network)**
```cpp
void GameClient::sendInput() {
    int8_t moveX = static_cast<int8_t>(_input.right) - static_cast<int8_t>(_input.left);
    int8_t moveY = static_cast<int8_t>(_input.down) - static_cast<int8_t>(_input.up);

    // CONVERSION: Input → Network
    auto packet = network::PacketBuilder::playerInput(
        _myNetworkId,
        moveX,
        moveY,
        _input.shoot,
        _inputSequence++
    );

    _network->send(packet);
}
```

---

## Lobby System

### LobbyServer

The `LobbyServer` manages lobbies using TCP for reliable communication.
```cpp
class LobbyServer {
public:
    LobbyServer(ITcpServerPtr server);

    bool start(uint16_t port);
    void update();  // Call in game loop

private:
    void handleCreateLobby(TcpClientId clientId, const CreateLobbyRequest& req);
    void handleJoinLobby(TcpClientId clientId, const JoinLobbyRequest& req);
    void handleLeaveLobby(TcpClientId clientId, uint32_t lobbyId);
    void handleListLobbies(TcpClientId clientId);
    void handleSetReady(TcpClientId clientId, bool ready);
    void handleStartGame(TcpClientId clientId, uint32_t lobbyId);
    void handleChatMessage(TcpClientId clientId, const char* message);
    void handleDisconnect(TcpClientId clientId);

    std::unordered_map<uint32_t, Lobby> _lobbies;
    std::unordered_map<TcpClientId, uint32_t> _clientLobby;
};
```

### LobbyClient
```cpp
class LobbyClient {
public:
    LobbyClient(ITcpClientPtr client);

    bool connect(const std::string& host, uint16_t port);
    void disconnect();
    void update();

    // Actions
    void createLobby(const std::string& name, const std::string& playerName, uint8_t max = 4);
    void joinLobby(uint32_t lobbyId, const std::string& playerName);
    void leaveLobby();
    void listLobbies();
    void setReady(bool ready);
    void startGame();
    void sendChat(const std::string& message);

    // Callbacks
    void onLobbyCreated(std::function<void(uint32_t lobbyId)> cb);
    void onLobbyJoined(std::function<void(const LobbyInfo&, const std::vector<PlayerInfo>&)> cb);
    void onPlayerJoined(std::function<void(const PlayerInfo&)> cb);
    void onPlayerLeft(std::function<void(uint32_t playerId)> cb);
    void onPlayerReady(std::function<void(uint32_t playerId, bool ready)> cb);
    void onLobbyList(std::function<void(const std::vector<LobbyInfo>&)> cb);
    void onGameStarting(std::function<void(const std::string& ip, uint16_t port)> cb);
    void onChatReceived(std::function<void(const std::string& sender, const std::string& msg)> cb);
    void onError(std::function<void(LobbyError, const std::string&)> cb);
};
```

---

## Usage Examples

### Complete Server Example
```cpp
#include "Server/GameServer.hpp"
#include "Network/Asio/AsioNetworkFactory.hpp"

int main() {
    // Create factory (only place with Asio!)
    network::AsioNetworkFactory factory;

    // Create game server
    GameServer server(factory);

    if (!server.start(4242)) {
        return 1;
    }

    // Game loop
    auto lastTime = std::chrono::steady_clock::now();

    while (server.isRunning()) {
        auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        server.update(dt);

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    return 0;
}
```

### Complete Client Example
```cpp
#include "Client/GameClient.hpp"
#include "Network/Asio/AsioNetworkFactory.hpp"
#include <SFML/Window.hpp>

int main() {
    network::AsioNetworkFactory factory;
    GameClient client(factory);

    client.onEntitySpawn([](uint32_t id, auto type, float x, float y) {
        std::cout << "Entity " << id << " spawned at (" << x << ", " << y << ")\n";
    });

    client.onGameEnd([](bool victory, int32_t score) {
        std::cout << (victory ? "Victory!" : "Defeat!") << " Score: " << score << "\n";
    });

    if (!client.connect("127.0.0.1", 4242)) {
        return 1;
    }

    sf::Window window(sf::VideoMode(800, 600), "R-Type");

    while (window.isOpen() && client.isConnected()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Read input
        InputState input;
        input.left = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
        input.right = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
        input.up = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
        input.down = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
        input.shoot = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

        client.setInput(input);
        client.update(0.016f);

        // Render...
    }

    return 0;
}
```

### Complete Lobby Example
```cpp
#include "Network/Asio/AsioNetworkFactory.hpp"
#include "Network/Protocol/LobbyTypes.hpp"

int main() {
    using namespace network::lobby;

    network::AsioNetworkFactory factory;
    auto tcpClient = factory.createTcpClient();

    tcpClient->onConnect([]() {
        std::cout << "Connected to lobby server\n";
    });

    tcpClient->onReceive([](const std::vector<uint8_t>& data) {
        auto msg = LobbyMessage::deserialize(data);

        switch (msg.getCommand()) {
            case LobbyCommand::LOBBY_CREATED: {
                LobbyCreatedResponse resp;
                msg >> resp;
                std::cout << "Lobby created: " << resp.lobbyId << "\n";
                break;
            }

            case LobbyCommand::GAME_STARTING: {
                GameStartingResponse resp;
                msg >> resp;
                std::cout << "Game starting! Connect to " << resp.serverIp
                          << ":" << resp.serverPort << "\n";
                // Now connect UDP client to game server...
                break;
            }

            case LobbyCommand::ERROR: {
                ErrorResponse resp;
                msg >> resp;
                std::cout << "Error: " << resp.message << "\n";
                break;
            }

            default:
                break;
        }
    });

    if (!tcpClient->connect("127.0.0.1", 4240)) {
        return 1;
    }

    // Create a lobby
    auto createMsg = LobbyBuilder::createLobby("My Game", "Player1", 4);
    tcpClient->send(createMsg.serialize());

    // Game loop
    while (tcpClient->isConnected()) {
        tcpClient->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    return 0;
}
```

---

## Message Flow Diagrams

### Connection Flow
```
CLIENT                                SERVER
  │                                      │
  │─────── CONNECT (playerName) ────────>│
  │                                      │ Create player entity
  │                                      │ Assign ClientId
  │<────── CONNECT_ACK (clientId) ───────│
  │                                      │
  │<────── ENTITY_SPAWN (self) ──────────│
  │<────── ENTITY_SPAWN (other1) ────────│
  │<────── ENTITY_SPAWN (other2) ────────│
  │                                      │
  │              CONNECTED               │
```

### Gameplay Flow
```
CLIENT                                SERVER                              OTHER CLIENTS
  │                                      │                                      │
  │─── PLAYER_INPUT (move, shoot) ──────>│                                      │
  │                                      │ Update Velocity                      │
  │                                      │ Spawn missile if shoot               │
  │                                      │                                      │
  │                                      │────── ENTITY_SPAWN (missile) ───────>│
  │<───── ENTITY_SPAWN (missile) ────────│                                      │
  │                                      │                                      │
  │              ... tick ...            │                                      │
  │                                      │                                      │
  │<───── ENTITY_POSITION (all) ─────────│────── ENTITY_POSITION (all) ────────>│
  │                                      │                                      │
  │              ... collision ...       │                                      │
  │                                      │                                      │
  │<───── ENTITY_DESTROY (enemy) ────────│────── ENTITY_DESTROY (enemy) ───────>│
  │<───── SCORE_UPDATE ──────────────────│────── SCORE_UPDATE ─────────────────>│
```

### Lobby Flow
```
CLIENT 1                          LOBBY SERVER                         CLIENT 2
  │                                      │                                  │
  │── CREATE_LOBBY ("Room1", "Alice") ──>│                                  │
  │<──── LOBBY_CREATED (lobbyId=1) ──────│                                  │
  │                                      │                                  │
  │                                      │<── JOIN_LOBBY (1, "Bob") ────────│
  │<──── PLAYER_JOINED (Bob) ────────────│──── LOBBY_JOINED (info) ────────>│
  │                                      │                                  │
  │                                      │<── SET_READY (true) ─────────────│
  │<──── PLAYER_READY (Bob, true) ───────│──── PLAYER_READY (Bob, true) ───>│
  │                                      │                                  │
  │────── SET_READY (true) ─────────────>│                                  │
  │<──── PLAYER_READY (Alice, true) ─────│──── PLAYER_READY (Alice, true) ─>│
  │                                      │                                  │
  │────── START_GAME ───────────────────>│                                  │
  │                                      │ Create game server               │
  │<──── GAME_STARTING (ip, port) ───────│──── GAME_STARTING (ip, port) ───>│
  │                                      │                                  │
  │         Connect to UDP game server   │                                  │
```

---

## Error Handling

### Network Errors

Both UDP and TCP implementations provide error callbacks:
```cpp
client->onError([](const std::string& error) {
    std::cerr << "Network error: " << error << std::endl;
    // Handle reconnection, show UI message, etc.
});
```

### Lobby Errors

The lobby system uses typed error codes:
```cpp
tcpClient->onReceive([](const std::vector<uint8_t>& data) {
    auto msg = LobbyMessage::deserialize(data);

    if (msg.getCommand() == LobbyCommand::ERROR) {
        ErrorResponse resp;
        msg >> resp;

        switch (resp.errorCode) {
            case LobbyError::LOBBY_FULL:
                showMessage("This lobby is full");
                break;
            case LobbyError::NOT_HOST:
                showMessage("Only the host can start the game");
                break;
            case LobbyError::PLAYERS_NOT_READY:
                showMessage("Not all players are ready");
                break;
            default:
                showMessage(resp.message);
                break;
        }
    }
});
```

### Disconnection Handling
```cpp
// Client
client->onDisconnect([]() {
    std::cout << "Disconnected from server\n";
    // Show reconnection UI, return to menu, etc.
});

// Server
server->onDisconnect([](ClientId clientId) {
    std::cout << "Client " << clientId << " disconnected\n";
    // Clean up player entity, notify other players, etc.
});
```

---

## Best Practices

### 1. Always Use Interfaces
```cpp
// Good - uses interface
void setupNetwork(network::INetworkFactory& factory) {
    auto client = factory.createClient();
}

// Bad - directly uses Asio
void setupNetwork() {
    auto client = std::make_unique<AsioClient>();  // Asio dependency!
}
```

### 2. Single Factory Location

Only create the factory in `main()`:
```cpp
// main.cpp - ONLY place with Asio include
#include "Network/Asio/AsioNetworkFactory.hpp"

int main() {
    network::AsioNetworkFactory factory;
    GameServer server(factory);  // Pass factory, not Asio types
    // ...
}
```

### 3. Poll in Game Loop

Always call `poll()` in your game loop:
```cpp
while (running) {
    client->poll();   // Process network events
    // ... rest of game loop
}
```

### 4. Use PacketBuilder/LobbyBuilder
```cpp
// Good - clear and type-safe
auto packet = PacketBuilder::entitySpawn(42, EntityType::PLAYER, 100, 200);

// Bad - manual construction
Packet packet(PacketType::ENTITY_SPAWN);
packet << EntitySpawn{42, EntityType::PLAYER, 100, 200, 0, 0, 100};
```

### 5. Handle All Packet Types
```cpp
void onPacketReceived(const Packet& packet) {
    switch (packet.getType()) {
        case PacketType::ENTITY_SPAWN:
            handleEntitySpawn(packet);
            break;
        case PacketType::ENTITY_POSITION:
            handleEntityPosition(packet);
            break;
        // ... handle ALL types
        default:
            std::cerr << "Unknown packet type\n";
            break;
    }
}
```

---

## Summary

| Component | Protocol | Purpose |
|-----------|----------|---------|
| `IClient` / `IServer` | UDP | Real-time gameplay |
| `ITcpClient` / `ITcpServer` | TCP | Lobby management |
| `Packet` / `PacketBuilder` | UDP | Message construction |
| `LobbyMessage` / `LobbyBuilder` | TCP | Lobby messages |
| `GameServer` | UDP + ECS | Server-side game logic |
| `GameClient` | UDP + ECS | Client-side game logic |
| `LobbyServer` | TCP | Lobby management server |
| `LobbyClient` | TCP | Lobby management client |
| `NetworkId` | ECS | Entity ID mapping |

---

## Quick Reference

### UDP Packet Types

| Type | Direction | Description |
|------|-----------|-------------|
| `CONNECT` | C → S | Client requests connection |
| `CONNECT_ACK` | S → C | Server accepts connection |
| `DISCONNECT` | Both | Connection terminated |
| `PLAYER_INPUT` | C → S | Client input state |
| `ENTITY_SPAWN` | S → C | New entity created |
| `ENTITY_DESTROY` | S → C | Entity removed |
| `ENTITY_POSITION` | S → C | Position update |
| `ENTITY_HEALTH` | S → C | Health update |
| `GAME_START` | S → C | Game begins |
| `GAME_END` | S → C | Game over |
| `SCORE_UPDATE` | S → C | Score changed |
| `PING` / `PONG` | Both | Latency measurement |

### TCP Lobby Commands

| Command | Direction | Description |
|---------|-----------|-------------|
| `CREATE_LOBBY` | C → S | Create new lobby |
| `JOIN_LOBBY` | C → S | Join existing lobby |
| `LEAVE_LOBBY` | C → S | Leave current lobby |
| `LIST_LOBBIES` | C → S | Request lobby list |
| `SET_READY` | C → S | Toggle ready status |
| `START_GAME` | C → S | Host starts game |
| `LOBBY_CREATED` | S → C | Lobby created response |
| `LOBBY_JOINED` | S → C | Joined lobby response |
| `PLAYER_JOINED` | S → C | Player joined notification |
| `PLAYER_LEFT` | S → C | Player left notification |
| `PLAYER_READY` | S → C | Ready status changed |
| `GAME_STARTING` | S → C | Game starting (with server info) |
| `LOBBY_LIST` | S → C | List of lobbies |
| `ERROR` | S → C | Error occurred |