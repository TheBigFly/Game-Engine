# RFC-001: Lobby Management Protocol (LMP) & Running Game Protocol

**Project:** R-Type
**Status:** Draft
**Author:** R-Type Dev Team
**Last Updated:** 2025-12-14

-----

## 1\. Abstract

This document describes the networking protocol used for the **R-Type** project. It is divided into two distinct phases:

1.  **LMP (Lobby Management Protocol):** A TCP-based protocol for connection, lobby listing, room creation, and player grouping.
2.  **RGP (Running Game Protocol):** A UDP-based protocol for real-time game state synchronization.

## 2\. Data Types & Structures

All multi-byte types are sent in **Big-Endian** (Network Byte Order) unless otherwise specified.

### 2.1. Primitives

| Type | Size | Description |
| :--- | :--- | :--- |
| `uint8` | 1 byte | Unsigned 8-bit integer |
| `uint16` | 2 bytes | Unsigned 16-bit integer |
| `char` | 1 byte | ASCII Character |

### 2.2. LobbyData Structure

The core structure defining a game room. This structure must be **packed** (no compiler padding bytes allowed) to ensure a consistent size of 130 bytes.

**Total Size:** 130 Bytes

```c
// Implementation note: use #pragma pack(push, 1) in C++
struct LobbyData {
    uint8_t id;              // Lobby ID
    uint8_t status;          // 0 = WAITING, 1 = RUNNING
    char playerNames[4][32]; // Fixed size: 4 slots x 32 chars
                             // Unused slots or remaining chars must be zero-filled (0x00)
};
```

-----

## 3\. TCP Protocol (Lobby Phase)

**Header Format:** `[PAKAGE SIZE (4 bytes)]+ [OPCODE (1 byte)] + [PAYLOAD (Variable)]`

### 3.1. Command Summary

| Opcode | Mnemonic | Direction | Description |
| :--- | :--- | :--- | :--- |
| `0x01` | **CONNECT** | Client → Server | Handshake to establish connection. |
| `0x02` | **LOBBY\_LIST** | Server → Client | Broadcast of available lobbies. |
| `0x03` | **CREATE\_LOBBY** | Client → Server | Request to initialize a new lobby. |
| `0x04` | **JOIN\_LOBBY** | Client → Server | Request to enter an existing lobby. |
| `0x05` | **GAME\_START** | Server → Client | Notify transition to UDP phase. |
| `0x06` | **GAME\_END** | Server → Client | Notify game result (Win/Loss). |
| `0x07` | **LAUNCH\_GAME** | Client → Server | Request to start the match. |
| `0x08` | **LEAVE\_LOBBY** | Client → Server | Request to exit the current lobby. |

### 3.2. Detailed Packet Definitions

#### 0x01 - CONNECT

Establishes the initial session with the Lobby Manager.
```
  * **Request:** `[0x01]`
  * **Response:**
      * **OK:** `[0x01, 0x01]`
      * **KO:** `[0x01, 0x00]`
```

#### 0x02 - LOBBY\_LIST

Sent automatically by the server to all connected clients whenever the lobby list changes (creation, deletion, status change).
```
  * **Packet:** `[0x02, NbOfLobbies, LobbyData[], ...]`
      * `NbOfLobbies` (uint8): Number of structures following.
      * `LobbyData`: 130-byte structure array. Total payload size = `1 + (NbOfLobbies * 130)`.
```

#### 0x03 - CREATE\_LOBBY

Asks the server to generate a new lobby instance.
```
  * **Request:** `[0x03]`
  * **Response:**
      * **OK:** `[0x03, 0x01, LobbyData]` (Returns the newly created lobby info).
      * **KO:** `[0x03, 0x00]`
  * **Note:** The created lobby is **empty**. The creator is **not** automatically joined and must send a `JOIN_LOBBY` packet immediately after.
```

#### 0x04 - JOIN\_LOBBY

Asks to join a specific lobby slot.
```
  * **Request:** `[0x04, LobbyID, NameSize, NameChars...]`
      * `LobbyID` (uint8): ID of the target lobby.
      * `NameSize` (uint8): Length of the name (must be \< 32).
      * `NameChars`: The string characters.
  * **Server Logic:** The server must copy `NameChars` into the `LobbyData` slot and fill the remaining bytes of the 32-byte buffer with `0x00`.
  * **Response:**
      * **OK:** `[0x04, 0x01]`
      * **KO:** `[0x04, 0x00]` (e.g., Lobby full, Lobby doesn't exist).
```

#### 0x05 - GAME\_START

Server notifies clients in a lobby that the game loop is starting. Clients should bind their UDP sockets.
```
  * **Packet:** `[0x05, UDP_Port]`
      * `UDP_Port` (uint16): The port on which the server listens for game packets (Big-Endian).
```

#### 0x06 - GAME\_END
```
Notifies clients that the match has finished.

  * **Packet:** `[0x06, ResultCode]`
      * `ResultCode` (uint8): `0x00` = Defeat, `0x01` = Victory.
```

#### 0x07 - LAUNCH\_GAME

A client requests the game to start.
```
  * **Request:** `[0x07, LobbyID]`
  * **Rule:** Any client inside the lobby can trigger this, regardless of the number of players or join order.
```

#### 0x08 - LEAVE\_LOBBY
```
A client wishes to exit their current lobby.

  * **Request:** `[0x08, LobbyID]`
  * **Response:**
      * **OK:** `[0x08, 0x01]`
      * **KO:** `[0x08, 0x00]`
```

-----

## 4\. Workflow Logic

### 4.1. Connection & Updates

1.  Client connects (TCP).
2.  Server acknowledges (`0x01`).
3.  Server **automatically** sends the current `LOBBY_LIST` (`0x02`).
4.  If any `LobbyData` changes (someone joins, leaves, creates a room), the server broadcasts the updated `LOBBY_LIST` to **all** connected clients.

### 4.2. Creation Sequence

1.  Client A sends `CREATE_LOBBY`.
2.  Server creates a lobby (Empty, Status: Waiting) and returns OK + Struct.
3.  Client A sends `JOIN_LOBBY` to enter the room they just created.

### 4.3. Launch Sequence

1.  Any Client in Lobby X sends `LAUNCH_GAME`.
2.  Server updates Lobby X status to `RUNNING` (1).
3.  Server broadcasts `LOBBY_LIST` (Lobby X is now visible as Running).
4.  Server sends `GAME_START` (`0x05`) + UDP Port to all clients in Lobby X.
5.  Clients switch to UDP communication.

### 4.4. Disconnection Handling

If a client disconnects unexpectedly (TCP socket closed):

1.  The Server detects the socket closure.
2.  The Server removes the player from their current lobby (if any).
3.  The Server updates the `LobbyData`.
4.  The Server broadcasts the new `LOBBY_LIST` to remaining clients.

-----

## 5\. UDP Protocol (Running Game Phase)

The Running Game Protocol (RGP) handles real-time game state synchronization between the server and clients during active gameplay. UDP is chosen for its low latency characteristics, accepting occasional packet loss in favor of speed.

### 5.1. Packet Structure

**Header Format:** Fixed 19-byte header followed by variable payload.

```c
// All multi-byte values are Little-Endian for UDP packets
#pragma pack(push, 1)
struct PacketHeader {
    uint32_t magic;        // 0x52545950 ("RTYP")
    uint8_t  type;         // PacketType enum
    uint16_t payloadSize;  // Size of payload in bytes
    uint32_t sequence;     // Packet sequence number
    uint32_t timestamp;    // Milliseconds since connection
    uint32_t clientId;     // Client identifier (0 for server)
};
#pragma pack(pop)
```

**Total Header Size:** 19 Bytes

-----

### 5.2. Packet Type Summary

| Opcode | Mnemonic | Direction | Description |
| :--- | :--- | :--- | :--- |
| `0x09` | **CONNECT** | Client → Server | Request to join game session. |
| `0x0A` | **CONNECT_ACK** | Server → Client | Acknowledgment with assigned ClientId. |
| `0x0B` | **DISCONNECT** | Both | Notify disconnection. |
| `0x0C` | **PING** | Client → Server | Latency measurement request. |
| `0x0D` | **PONG** | Server → Client | Latency measurement response. |
| `0x10` | **PLAYER_INPUT** | Client → Server | Client input state (movement, shoot). |
| `0x11` | **PLAYER_POSITION** | Server → Client | Authoritative player position. |
| `0x12` | **PLAYER_SHOOT** | Client → Server | Player fire request. |
| `0x13` | **PLAYER_DEATH** | Server → Client | Player death notification. |
| `0x14` | **PLAYER_RESPAWN** | Server → Client | Player respawn notification. |
| `0x20` | **ENTITY_SPAWN** | Server → Client | New entity creation. |
| `0x21` | **ENTITY_DESTROY** | Server → Client | Entity removal. |
| `0x22` | **ENTITY_POSITION** | Server → Client | Entity position update. |
| `0x23` | **ENTITY_HEALTH** | Server → Client | Entity health update. |
| `0x30` | **GAME_START** | Server → Client | Game session begins. |
| `0x31` | **GAME_END** | Server → Client | Game session ends (Victory/Defeat). |
| `0x33` | **SCORE_UPDATE** | Server → Client | Player score changed. |
| `0x34` | **LEVEL_CHANGE** | Server → Client | Level transition. |

-----

### 5.3. Entity Types

Entities are categorized by type for spawn/collision logic:

| Value | Mnemonic | Description |
| :--- | :--- | :--- |
| `0` | PLAYER | Player ship |
| `10` | PLAYER_MISSILE | Player projectile |
| `11` | PLAYER_LASER | Player laser beam |
| `12` | PLAYER_BOMB | Player bomb |
| `20` | ENEMY_BASIC | Standard enemy |
| `21` | ENEMY_FAST | Fast enemy (sine wave) |
| `22` | ENEMY_TANK | High HP enemy |
| `23` | ENEMY_SHOOTER | Enemy that fires back |
| `24` | ENEMY_BOSS | Boss enemy |
| `30` | ENEMY_MISSILE | Enemy projectile |
| `40-43` | POWERUP_* | Power-ups (WEAPON, HEALTH, SHIELD, SPEED) |

-----

### 5.4. Detailed Packet Definitions

#### 0x09 - CONNECT

Client requests to join the game session after receiving `GAME_START` from TCP.

*  **Payload:**

```c
struct Connect {
    char playerName[32];  // Null-terminated, zero-padded
};
```

*  **Size:** 32 bytes

#### 0x0A - CONNECT_ACK

Server acknowledges connection and assigns identifiers.

*  **Payload:**

```c
struct ConnectAck {
    uint32_t clientId;    // Assigned client identifier
    uint32_t tickRate;    // Server tick rate (default: 60)
};
```

*  **Size:** 8 bytes

#### 0x0B - DISCONNECT

Notify connection termination.

*  **Payload:**

```c
struct Disconnect {
    uint32_t clientId;    // Disconnecting client
    uint8_t  reason;      // 0=Normal, 1=Kicked, 2=Timeout
};
```

*  **Size:** 5 bytes

#### 0x10 - PLAYER_INPUT

Client sends input state. Server is authoritative.

*  **Payload:**

```c
struct PlayerInput {
    uint8_t  playerId;    // Player's network ID
    int8_t   moveX;       // -1 (left), 0 (none), +1 (right)
    int8_t   moveY;       // -1 (up), 0 (none), +1 (down)
    bool     shoot;       // Fire weapon
    uint32_t sequence;    // Input sequence for reconciliation
};
```

*  **Size:** 8 bytes
*  **Rate:** Sent every frame (~60 Hz)

#### 0x20 - ENTITY_SPAWN

Server notifies clients of a new entity.

*  **Payload:**

```c
struct EntitySpawn {
    uint32_t   entityId;   // Unique network ID
    uint8_t    type;       // EntityType enum
    float      x;          // Initial X position
    float      y;          // Initial Y position
    float      velocityX;  // Initial X velocity
    float      velocityY;  // Initial Y velocity
    int32_t    health;     // Initial health points
};
```

*  **Size:** 25 bytes

#### 0x21 - ENTITY_DESTROY

Server notifies entity removal.

*  **Payload:**

```c
struct EntityDestroy {
    uint32_t entityId;    // Entity to destroy
};
```

*  **Size:** 4 bytes

#### 0x22 - ENTITY_POSITION

Server broadcasts authoritative positions.

*  **Payload:**

```c
struct EntityPosition {
    uint32_t entityId;    // Entity network ID
    float    x;           // Current X position
    float    y;           // Current Y position
    float    velocityX;   // Current X velocity
    float    velocityY;   // Current Y velocity
};
```

*  **Size:** 20 bytes
*  **Rate:** Broadcast every 50ms (20 Hz)

#### 0x23 - ENTITY_HEALTH

Server notifies health change.

*  **Payload:**

```c
struct EntityHealth {
    int32_t entityId;      // Entity network ID
    int8_t  currentHealth; // Current HP
    int8_t  maxHealth;     // Maximum HP
};
```

*  **Size:** 6 bytes

#### 0x30 - GAME_START

Server signals game session start.

*  **Payload:**

```c
struct GameStart {
    uint8_t  levelId;         // Level identifier
    uint8_t  maxPlayers;      // Maximum player count
    uint8_t  currentPlayers;  // Connected player count
    uint32_t seed;            // Random seed for determinism
};
```

*  **Size:** 7 bytes

#### 0x31 - GAME_END

Server signals game conclusion.

*  **Payload:**

```c
struct GameEnd {
    bool     victory;      // true = Victory, false = Defeat
    uint32_t finalScore;   // Total team score
    uint32_t timePlayed;   // Game duration in seconds
};
```

*  **Size:** 9 bytes

#### 0x33 - SCORE_UPDATE

Server notifies score change.

*  **Payload:**

```c
struct ScoreUpdate {
    uint8_t  playerId;    // Player network ID
    uint32_t score;       // New total score
};
```

*  **Size:** 5 bytes

-----

### 5.5. Server Game Loop

The server operates on a fixed tick rate of **60 Hz** (~16.67ms per tick).

#### 5.5.1. Game States

| State | Description |
| :--- | :--- |
| `WAITING_PLAYERS` | Waiting for minimum players to connect. |
| `RUNNING` | Active gameplay. |
| `VICTORY` | Level completed successfully. |
| `DEFEAT` | All players eliminated. |
| `ENDED` | Session terminated. |

#### 5.5.2. Tick Sequence

```
┌─────────────────────────────────────────────────────────────┐
│                    SERVER TICK (16.67ms)                    │
├─────────────────────────────────────────────────────────────┤
│  1. Network Poll                                            │
│     └─ Process incoming PLAYER_INPUT packets                │
│                                                             │
│  2. Wave Manager Update                                     │
│     └─ Spawn enemies based on level script                  │
│                                                             │
│  3. Systems Update                                          │
│     ├─ Movement System (Position += Velocity × dt)          │
│     ├─ Enemy AI System (Update enemy behaviors)             │
│     ├─ Collision System (Detect & resolve collisions)       │
│     ├─ Bounds System (Remove out-of-bounds entities)        │
│     └─ Lifetime System (Remove expired projectiles)         │
│                                                             │
│  4. Collision Processing                                    │
│     ├─ Apply damage                                         │
│     ├─ Destroy entities                                     │
│     ├─ Update scores                                        │
│     └─ Spawn power-ups                                      │
│                                                             │
│  5. Position Sync (every 50ms)                              │
│     └─ Broadcast ENTITY_POSITION for all entities           │
│                                                             │
│  6. State Check                                             │
│     ├─ Level complete + no enemies → VICTORY                │
│     └─ All players dead → DEFEAT                            │
└─────────────────────────────────────────────────────────────┘
```

-----

### 5.6. Client Game Loop

#### 5.6.1. Tick Sequence

```
┌─────────────────────────────────────────────────────────────┐
│                    CLIENT TICK (16.67ms)                    │
├─────────────────────────────────────────────────────────────┤
│  1. Network Poll                                            │
│     └─ Process incoming packets                             │
│         ├─ ENTITY_SPAWN → Create local entity               │
│         ├─ ENTITY_DESTROY → Remove local entity             │
│         ├─ ENTITY_POSITION → Update positions               │
│         ├─ ENTITY_HEALTH → Update health bars               │
│         ├─ SCORE_UPDATE → Update UI                         │
│         └─ GAME_END → Show result screen                    │
│                                                             │
│  2. Input Capture                                           │
│     └─ Read keyboard state                                  │
│                                                             │
│  3. Send Input (every 16ms)                                 │
│     └─ Send PLAYER_INPUT packet                             │
│                                                             │
│  4. Local Systems                                           │
│     ├─ Movement System (client-side prediction)             │
│     └─ Render System                                        │
└─────────────────────────────────────────────────────────────┘
```

-----

### 5.7. Entity Synchronization

#### 5.7.1. Network ID Mapping

Each entity has a **Network ID** (server-assigned) mapped to a **Local Entity ID** (client-specific).

```
SERVER                         CLIENT
┌──────────────┐               ┌──────────────┐
│ Entity 0     │               │ Entity 0     │
│ NetworkId: 1 │◄─────────────►│ NetworkId: 1 │
│ (Player 1)   │               │ _networkToEntity[1] = 0
├──────────────┤               ├──────────────┤
│ Entity 1     │               │ Entity 1     │
│ NetworkId: 2 │◄─────────────►│ NetworkId: 2 │
│ (Enemy)      │               │ _networkToEntity[2] = 1
└──────────────┘               └──────────────┘
```

#### 5.7.2. Spawn Flow

```
SERVER                                      CLIENT
   │                                           │
   │──── ENTITY_SPAWN (id=5, type=ENEMY) ─────>│
   │                                           │ 1. spawn_entity()
   │                                           │ 2. Add Position, Velocity, Health
   │                                           │ 3. Add NetworkId{5}
   │                                           │ 4. _networkToEntity[5] = localId
   │                                           │
```

-----

### 5.8. Collision Rules

| Entity A | Entity B | Result |
| :--- | :--- | :--- |
| PLAYER_MISSILE | ENEMY_* | Damage enemy, destroy missile |
| ENEMY_MISSILE | PLAYER | Damage player, destroy missile |
| ENEMY_* | PLAYER | Damage player (contact damage) |
| POWERUP_* | PLAYER | Apply effect, destroy powerup |

-----

### 5.9. Configuration Constants

| Constant | Value | Description |
| :--- | :--- | :--- |
| `TICK_RATE` | 60 | Server ticks per second |
| `SYNC_INTERVAL` | 50ms | Position broadcast interval |
| `SCREEN_WIDTH` | 800 | Game area width |
| `SCREEN_HEIGHT` | 600 | Game area height |
| `PLAYER_SPEED` | 200 | Player movement speed |
| `MISSILE_SPEED` | 500 | Player projectile speed |
| `MISSILE_DAMAGE` | 25 | Player projectile damage |
| `PLAYER_FIRE_COOLDOWN` | 0.25s | Time between shots |

-----

### 5.10. Disconnection Handling

1. Server detects UDP timeout (no packets for 30s).
2. Server destroys player entity.
3. Server broadcasts `ENTITY_DESTROY` for the player.
4. If `getAlivePlayerCount() == 0` → Game state becomes `DEFEAT`.
