# G-CPP-500-PAR-5-2-rtype-10

-----

# RFC-001: Lobby Management Protocol (LMP) & Running Game Protocol

**Project:** R-Type
**Status:** Draft
**Author:** R-Type Dev Team
**Last Updated:** 2023-10-27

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

**Header Format:** `[OPCODE (1 byte)] + [PAYLOAD (Variable)]`

### 3.1. Command Summary

| Opcode | Mnemonic | Direction | Description |
| :--- | :--- | :--- | :--- |
| `0x01` | **CONNECT** | Client \&to; Server | Handshake to establish connection. |
| `0x02` | **LOBBY\_LIST** | Server \&to; Client | Broadcast of available lobbies. |
| `0x03` | **CREATE\_LOBBY** | Client \&to; Server | Request to initialize a new lobby. |
| `0x04` | **JOIN\_LOBBY** | Client \&to; Server | Request to enter an existing lobby. |
| `0x05` | **GAME\_START** | Server \&to; Client | Notify transition to UDP phase. |
| `0x06` | **GAME\_END** | Server \&to; Client | Notify game result (Win/Loss). |
| `0x07` | **LAUNCH\_GAME** | Client \&to; Server | Request to start the match. |
| `0x08` | **LEAVE\_LOBBY** | Client \&to; Server | Request to exit the current lobby. |

### 3.2. Detailed Packet Definitions

#### 0x01 - CONNECT

Establishes the initial session with the Lobby Manager.

  * **Request:** `[0x01]`
  * **Response:**
      * **OK:** `[0x01, 0x01]`
      * **KO:** `[0x01, 0x00]`

#### 0x02 - LOBBY\_LIST

Sent automatically by the server to all connected clients whenever the lobby list changes (creation, deletion, status change).

  * **Packet:** `[0x02, NbOfLobbies, LobbyData[], ...]`
      * `NbOfLobbies` (uint8): Number of structures following.
      * `LobbyData`: 130-byte structure array. Total payload size = `1 + (NbOfLobbies * 130)`.

#### 0x03 - CREATE\_LOBBY

Asks the server to generate a new lobby instance.

  * **Request:** `[0x03]`
  * **Response:**
      * **OK:** `[0x03, 0x01, LobbyData]` (Returns the newly created lobby info).
      * **KO:** `[0x03, 0x00]`
  * **Note:** The created lobby is **empty**. The creator is **not** automatically joined and must send a `JOIN_LOBBY` packet immediately after.

#### 0x04 - JOIN\_LOBBY

Asks to join a specific lobby slot.

  * **Request:** `[0x04, LobbyID, NameSize, NameChars...]`
      * `LobbyID` (uint8): ID of the target lobby.
      * `NameSize` (uint8): Length of the name (must be \< 32).
      * `NameChars`: The string characters.
  * **Server Logic:** The server must copy `NameChars` into the `LobbyData` slot and fill the remaining bytes of the 32-byte buffer with `0x00`.
  * **Response:**
      * **OK:** `[0x04, 0x01]`
      * **KO:** `[0x04, 0x00]` (e.g., Lobby full, Lobby doesn't exist).

#### 0x05 - GAME\_START

Server notifies clients in a lobby that the game loop is starting. Clients should bind their UDP sockets.

  * **Packet:** `[0x05, UDP_Port]`
      * `UDP_Port` (uint16): The port on which the server listens for game packets (Big-Endian).

#### 0x06 - GAME\_END

Notifies clients that the match has finished.

  * **Packet:** `[0x06, ResultCode]`
      * `ResultCode` (uint8): `0x00` = Defeat, `0x01` = Victory.

#### 0x07 - LAUNCH\_GAME

A client requests the game to start.

  * **Request:** `[0x07, LobbyID]`
  * **Rule:** Any client inside the lobby can trigger this, regardless of the number of players or join order.

#### 0x08 - LEAVE\_LOBBY

A client wishes to exit their current lobby.

  * **Request:** `[0x08, LobbyID]`
  * **Response:**
      * **OK:** `[0x08, 0x01]`
      * **KO:** `[0x08, 0x00]`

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

> **[TBD]** This section is reserved for the R-Type In-Game Network Protocol.
>
> *Planned features:*
>
>   * *Entity Synchronization (Position, Velocity)*
>   * *Input Transmission*
>   * *Event Handling (Shoot, Hit, Death)*
