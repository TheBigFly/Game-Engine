# RFC-001: Lobby Management Protocol (LMP) & Running Game Protocol

**Project:** R-Type
**Status:** Draft
**Author:** R-Type Dev Team
**Last Updated:** 2026-01-18

---

## 1. ABSTRACT

This document describes the networking protocol used for the R-Type project. It is divided into two distinct phases:

1. **LMP (Lobby Management Protocol):** A TCP-based protocol for connection, lobby listing, room creation, chat, and player grouping.
2. **RGP (Running Game Protocol):** A UDP-based protocol for real-time game state synchronization.

---

## 2. DATA TYPES & STRUCTURES

All multi-byte types are sent in **Little-Endian** unless otherwise specified.

### 2.1. Primitives

| Type | Size | Description |
| --- | --- | --- |
| `u8` | 1 byte | Unsigned 8-bit integer |
| `u16` | 2 bytes | Unsigned 16-bit integer |
| `char` | 1 byte | ASCII Character |
| `String` | Var | Length-prefixed string: `[Length (u8)]` + `[Chars...]` |

### 2.2. Enums

* **GameMode (u8):**
* `0x00` = NORMAL
* `0x01` = ENDLESS


* **ResponseStatus (u8):**
* `0x00` = KO (Failure)
* `0x01` = OK (Success)


* **ServerStatus (u8):**
* `0x00` = WAITING
* `0x01` = RUNNING


* **GameResult (u8):**
* `0x00` = DEFEAT
* `0x01` = VICTORY



### 2.3. LobbyData Structure

The core structure defining a game room. This structure is sent as a raw binary block (POD) in lists.

**Total Size:** 163 Bytes

```text
Structure Layout:
[Offset]  [Type]         [Name]         [Description]
00        u8             id             Lobby Unique ID
01        u8             status         ServerStatus (0=Wait, 1=Run)
02        u8             gameMode       GameMode (0=Normal, 1=Endless)
03        char[32]       name           Lobby Name (Fixed size, 0-padded)
35        char[32][4]    playerNames    4 Slots x 32 chars (Fixed size)
                                        Empty slots are 0-filled.

```

---

## 3. TCP PROTOCOL (LOBBY PHASE)

**Header Format:** The TCP stream assumes a generic payload wrapper. The first byte of any payload determines the Command ID.

### 3.1. Command Summary

| Opcode | Mnemonic | Direction | Description |
| --- | --- | --- | --- |
| `0x01` | **CONNECT** | Client <-> Srv | Handshake / Acknowledge. |
| `0x02` | **LOBBY_LIST** | Server -> Client | Broadcast available lobbies. |
| `0x03` | **CREATE_LOBBY** | Client <-> Srv | Request new lobby / Ack. |
| `0x04` | **JOIN_LOBBY** | Client <-> Srv | Enter lobby / Ack. |
| `0x05` | **GAME_START** | Server -> Client | Notify UDP phase start. |
| `0x06` | **GAME_END** | Server -> Client | Notify game result. |
| `0x07` | **LAUNCH_GAME** | Client -> Server | Request to start match. |
| `0x08` | **LEAVE_LOBBY** | Client <-> Srv | Exit lobby / Ack. |
| `0x09` | **DELETE_LOBBY** | Client <-> Srv | Remove lobby / Ack. |
| `0x0A` | **LOBBY_CHAT** | Client <-> Srv | Chat messaging. |
| `0x0B` | **CHANGE_MODE** | Client <-> Srv | Update Game Mode. |

### 3.2. Detailed Packet Definitions

* **[0x01] CONNECT**
* Establishes the initial session.
* **Request:** `[0x01]`
* **Response:** `[0x01, Status (u8)]` (Status: 0x01=OK, 0x00=KO).


* **[0x02] LOBBY_LIST**
* Sent automatically by server when the lobby list changes.
* **Packet:** `[0x02, Count, LobbyData[]...]`
* `Count (u8)`: Number of structures following.
* `LobbyData`: 163-byte structure (see section 2.3).


* **[0x03] CREATE_LOBBY**
* Asks the server to generate a new lobby instance.
* **Request:** `[0x03, GameMode, NameString]`
* `GameMode (u8)`: 0=Normal, 1=Endless.
* `NameString (String)`: Length-prefixed lobby name.
* **Response:** `[0x03, Status, (Optional: LobbyData)]` (Full Struct appended if OK).


* **[0x04] JOIN_LOBBY**
* Asks to join a specific lobby slot.
* **Request:** `[0x04, LobbyID, PlayerNameString]`
* `LobbyID (u8)`: ID of target lobby.
* `PlayerNameString (String)`: Length-prefixed player name.
* **Response:** `[0x04, Status]`


* **[0x05] GAME_START**
* Notify clients to switch to UDP networking.
* **Packet:** `[0x05, UDP_Port, LevelID]`
* `UDP_Port (u16)`: Little-Endian port number.
* `LevelID (u8)`: Starting level index (default 1).


* **[0x06] GAME_END**
* Notify match finished.
* **Packet:** `[0x06, ResultCode]`
* `ResultCode (u8)`: 0x00=Defeat, 0x01=Victory.


* **[0x07] LAUNCH_GAME**
* Request game start (Host only).
* **Request:** `[0x07, LobbyID, LevelID]`


* **[0x08] LEAVE_LOBBY**
* Request to exit current lobby.
* **Request:** `[0x08, LobbyID]`
* **Response:** `[0x08, Status]`


* **[0x09] DELETE_LOBBY**
* Request to close/delete a lobby entirely (Admin/Host).
* **Request:** `[0x09, LobbyID]`
* **Response:** `[0x09, Status]`


* **[0x0A] LOBBY_CHAT**
* Text communication within the lobby.
* **Request:** `[0x0A, MessageString]`
* **Broadcast:** `[0x0A, SenderNameString, MessageString]`


* **[0x0B] CHANGE_MODE**
* Update the game mode of an existing lobby.
* **Request:** `[0x0B, LobbyID, GameMode]`
* **Response:** `[0x0B, Status]`



---

## 4. WORKFLOW LOGIC (Lobby Phase)

### 4.1. Connection & Updates

1. Client connects (TCP).
2. Server acknowledges with **CONNECT** response (0x01).
3. Server automatically sends current **LOBBY_LIST** (0x02).

### 4.2. Creation Sequence

1. Client A sends **CREATE_LOBBY** `[Mode, Name]`.
2. Server validates and sends Response `[OK, LobbyData]`.
3. Server broadcasts updated **LOBBY_LIST** to all connected clients.

### 4.3. Chat Sequence

1. Client A sends **LOBBY_CHAT** `["Hello"]`.
2. Server receives, appends sender name.
3. Server broadcasts **LOBBY_CHAT** `["Client A", "Hello"]` to all in lobby.

### 4.4. Launch Sequence

1. Host in Lobby X sends **LAUNCH_GAME**.
2. Server updates Lobby X status to **RUNNING** (1).
3. Server broadcasts **LOBBY_LIST** to notify others the room is closed/running.
4. Server sends **GAME_START** (0x05) + UDP Port + LevelID to Lobby X clients.
5. Clients initialize UDP sockets and handshake via RGP.

---

## 5. UDP PROTOCOL (RUNNING GAME PHASE)

The Running Game Protocol (RGP) handles real-time synchronization. Due to the support for multiple game modes, this section is divided into Common Transport, R-Type Protocol, and Bomberman Protocol.

### 5.1. Common Packet Structure

**Header Format:** Fixed 19-byte header + variable payload. All games use this header structure.

```text
Layout (Packed, Little-Endian):
[Offset]  [Type]  [Name]        [Description]
00        u32     magic         Magic Number: 0x52545950 ("RTYP")
04        u8      type          Packet ID (See 5.2)
05        u16     payloadSize   Size of the following data in bytes
07        u32     sequence      Packet sequence number (order/loss detection)
11        u32     timestamp     Milliseconds since connection start
15        u32     clientId      Sender ID (0 = Server)

```

### 5.2. Packet Type Ranges

The Packet ID determines how the payload is parsed:

* **0x00 - 0x3F:** R-Type & System Packets
* **100 - 255:** Bomberman Specific Packets

---

## 6. R-TYPE SPECIFIC PROTOCOL (RGP)

Optimized for 2D scrolling shooters with free coordinate movement.

### 6.1. R-Type Packet Summary

* `0x10` **PLAYER_INPUT**
* `0x11` **PLAYER_POSITION**
* `0x12` **PLAYER_SHOOT**
* `0x13` **PLAYER_DEATH**
* `0x20` **ENTITY_SPAWN**
* `0x21` **ENTITY_DESTROY**
* `0x24` **WORLD_UPDATE** (Snapshot)
* `0x33` **SCORE_UPDATE**

### 6.2. R-Type Payloads

**[0x10] PLAYER_INPUT (Client -> Server)**
Sent every tick to update player intent.

```text
Layout:
[u8]  playerId
[i8]  moveX      (-1, 0, 1)
[i8]  moveY      (-1, 0, 1)
[u8]  actions    Bitmask (Bit 0: Shoot, Bit 1: AttachPod)
[u32] sequence   Input sequence number

```

**[0x24] WORLD_UPDATE (Server -> Client)**
Aggregated snapshot of all moving entities. Replaces individual position updates to reduce overhead.

```text
Layout:
[u8] entityCount
[List of Entries...]

Entry Layout (20 Bytes per entity):
[u32] entityId
[f32] x          (Position X)
[f32] y          (Position Y)
[f32] velocityX
[f32] velocityY

```

**[0x20] ENTITY_SPAWN**

```text
Layout:
[u32] entityId
[u8]  type       (See 6.3 Entity Types)
[f32] x
[f32] y
[f32] velX
[f32] velY
[i32] health
[f32] width
[f32] height
[u8]  playerIndex (0-3, used for sprite coloring)

```

### 6.3. R-Type Entity Types (Enum u8)

* 00: **PLAYER**
* 10: **PLAYER_MISSILE**
* 12: **PLAYER_BOMB**
* 20: **ENEMY_BASIC**
* 24: **ENEMY_BOSS**
* 40: **POWERUP_WEAPON**

---

## 7. BOMBERMAN SPECIFIC PROTOCOL (BGP)

Optimized for Grid-based movement and state-heavy interactions.

### 7.1. Bomberman Packet Summary

* `100` (0x64) **BM_PLAYER_INPUT**
* `102` (0x66) **BM_BOMB_SPAWN**
* `103` (0x67) **BM_BOMB_EXPLODE**
* `109` (0x6D) **BM_GAME_STATE**
* `112` (0x70) **BM_MAP_INIT**

### 7.2. Bomberman Payloads

**[112] BM_MAP_INIT (Server -> Client)**
Sent on connection to define the grid.

```text
Layout:
[u8]       width   (Default: 15)
[u8]       height  (Default: 13)
[u8 array] cells   (Size = width * height)
                   Values: 0=Empty, 1=Indestructible, 2=Destructible

```

**[100] BM_PLAYER_INPUT (Client -> Server)**

```text
Layout:
[u8]  playerId
[i8]  dirX        (-1, 0, 1)
[i8]  dirY        (-1, 0, 1)
[u8]  placeBomb   (1 = Request bomb placement)
[u8]  dash        (1 = Request dash)
[u32] sequence

```

**[109] BM_GAME_STATE (Server -> Client)**
Periodic snapshot of game status (Timer, Players).

```text
Layout:
[u16] remainingTimeSeconds
[u8]  playerCount
[List of PlayerStates...] (Fixed size array of 4 structs)

PlayerState Layout:
[u8] playerId
[u8] gridX
[u8] gridY
[u8] lives
[u8] maxBombs
[u8] activeBombs
[u8] isAlive     (0/1)
[u8] bombRange
[u8] dashRange

```

**[102] BM_BOMB_SPAWN (Server -> Client)**

```text
Layout:
[u16] bombId
[u8]  ownerId
[u8]  gridX
[u8]  gridY

```

**[103] BM_BOMB_EXPLODE (Server -> Client)**

```text
Layout:
[u16] bombId
[u8]  gridX
[u8]  gridY
[u8]  rangeUp
[u8]  rangeDown
[u8]  rangeLeft
[u8]  rangeRight

```

**[108] BM_POWERUP_COLLECTED (Server -> Client)**

```text
Layout:
[u8] playerId
[u8] gridX
[u8] gridY
[u8] powerupType
[u8] newMaxBombs
[u8] newBombRange
[u8] newDashRange

```

### 7.3. Bomberman Constants

* **MAP_SIZE:** 15x13
* **GAME_DURATION:** 180 seconds

---

**END OF RFC-001**