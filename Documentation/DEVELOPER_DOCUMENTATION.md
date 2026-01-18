# R-Type Developer Documentation

## Table of Contents

1. [Introduction](#1-introduction)
2. [Project Structure](#2-project-structure)
3. [Architecture Overview](#3-architecture-overview)
4. [Core Concepts](#4-core-concepts)
5. [Main Systems](#5-main-systems)
6. [How To Add Features](#6-how-to-add-features)
7. [Contribution Guidelines](#7-contribution-guidelines)

---

## 1. Introduction

### What is R-Type?

R-Type is a **networked multiplayer arcade shoot'em up game**. Players control spaceships, shoot enemies, and progress through levels together.

### Project Philosophy

The codebase is split into **three independent libraries**:

| Library | Purpose | Used By |
|---------|---------|---------|
| **ECS** | Game logic engine | Server + Client |
| **Network** | TCP/UDP communication | Server + Client |
| **Graphical** | Rendering (SFML wrapper) | Client only |

**Why this separation?**
- The **Server** runs pure game logic (no graphics needed)
- The **Client** handles rendering and user input
- Libraries can be reused for other games (e.g., Bomberman)

### Technologies

| Technology | Purpose |
|------------|---------|
| C++17 | Programming language |
| CMake | Build system |
| Asio | Networking |
| SFML 3.0 | Graphics & Audio |
| vcpkg | Package manager |

---

## 2. Project Structure

```
R-Type/
├── Lib/                    # Reusable libraries
│   ├── Ecs/                # Game logic engine
│   ├── Network/            # Networking
│   └── Graphical/          # SFML wrapper
│
├── R-type/                 # The R-Type game
│   ├── Client/             # What players see
│   └── Server/             # Game logic & AI
│
├── Bomberman/              # Another game using the same libraries
├── Tests/                  # Unit tests
└── Documentation/          # You are here
```

---

## 3. Architecture Overview

### The Big Picture

![System Architecture](diagrams/system_architecture.png)

```
┌─────────────────────────────────────────────────────────────┐
│                      APPLICATIONS                           │
│                                                             │
│    ┌─────────────┐                    ┌─────────────┐       │
│    │   CLIENT    │                    │   SERVER    │       │
│    │             │                    │             │       │
│    │  Rendering  │◄───── Network ────►│  Game Logic │       │
│    │  User Input │                    │  Enemy AI   │       │
│    │  Menus      │                    │  Collisions │       │
│    └─────────────┘                    └─────────────┘       │
│                                                             │
├─────────────────────────────────────────────────────────────┤
│                       LIBRARIES                             │
│                                                             │
│    ┌─────────┐      ┌─────────┐      ┌─────────────┐        │
│    │   ECS   │      │ Network │      │  Graphical  │        │
│    │         │      │         │      │             │        │
│    │ Entities│      │  TCP    │      │  Sprites    │        │
│    │ Systems │      │  UDP    │      │  Text       │        │
│    └─────────┘      └─────────┘      │  Audio      │        │
│                                      └─────────────┘        │
└─────────────────────────────────────────────────────────────┘
```

### Client-Server Communication

![Network Communication Flow](diagrams/network_communication_flow.png)

The game uses **two communication phases**:

**Phase 1: Lobby (TCP)**
- Reliable connection
- Create/join rooms
- Player names

**Phase 2: Game (UDP)**
- Fast, real-time updates
- Player positions
- Enemy spawns
- Shooting events

```
CLIENT                                    SERVER
  │                                         │
  │◄──────── TCP: Lobby List ───────────────│
  │───────── TCP: Join Room ───────────────►│
  │◄──────── TCP: Game Start ───────────────│
  │                                         │
  │═════════════════════════════════════════│  (Switch to UDP)
  │                                         │
  │───────── UDP: Player Input ────────────►│
  │◄──────── UDP: Entity Positions ─────────│
  │◄──────── UDP: New Enemies ──────────────│
  │◄──────── UDP: Game End ─────────────────│
  │                                         │
```

---

## 4. Core Concepts

### 4.1 ECS (Entity Component System)

![ECS Core Structure](diagrams/ecs_core_structure.png)

The ECS is **the heart of the game**. It's a design pattern that separates:

| Concept | What it is | Example |
|---------|------------|---------|
| **Entity** | Just an ID number | Player = Entity #1 |
| **Component** | Data only (no logic) | Position = {x: 100, y: 200} |
| **System** | Logic only (no data) | Movement system updates positions |

**Why ECS?**
- Flexible: combine components to create any game object
- Performant: data is stored efficiently in memory
- Maintainable: logic is separated into small systems

**Example: What makes a Player?**

```
Player (Entity #1)
├── Position {x: 100, y: 200}
├── Velocity {x: 5, y: 0}
├── Health {current: 100, max: 100}
├── Collision {width: 32, height: 32}
├── Drawable {sprite: "player.png"}
└── NetworkId {id: 1}
```

**Example: What makes an Enemy?**

```
Enemy (Entity #2)
├── Position {x: 700, y: 300}
├── Velocity {x: -3, y: 0}
├── Health {current: 50, max: 50}
├── Collision {width: 48, height: 48}
├── Drawable {sprite: "enemy_basic.png"}
├── NetworkId {id: 2}
└── EntityType {type: ENEMY_BASIC}
```

### 4.2 Registry

The **Registry** is the central manager. It:
- Creates and destroys entities
- Stores all components
- Runs all systems

Think of it as the "database" of the game.

### 4.3 Components (Data)

Components are simple data containers. They have **no logic**.

| Component | Purpose | Fields |
|-----------|---------|--------|
| `Position` | Where is it? | x, y |
| `Velocity` | How fast is it moving? | x, y |
| `Health` | How much life? | current, max |
| `Collision` | Hitbox size | width, height |
| `Drawable` | How to render it | sprite path, animation |
| `NetworkId` | Unique ID for networking | id |
| `Input` | Player controls | left, right, up, down, shoot |
| `EntityType` | What kind of entity | PLAYER, ENEMY, MISSILE... |
| `Owner` | Who created it? | owner id (for missiles) |
| `Lifetime` | Auto-destroy timer | seconds remaining |

### 4.4 Systems (Logic)

Systems process entities that have specific components.

| System | What it does | Needs components |
|--------|--------------|------------------|
| `Movement` | Updates position based on velocity | Position + Velocity |
| `Collision` | Detects overlapping entities | Position + Collision |
| `Render` | Draws sprites on screen | Position + Drawable |
| `Input` | Reads keyboard and updates velocity | Input + Velocity |
| `EnemyAI` | Controls enemy behavior | Position + EntityType |
| `Lifetime` | Destroys expired entities | Lifetime |

**System execution order matters!**
1. Input → 2. Movement → 3. Collision → 4. Render

---

## 5. Main Systems

### 5.1 Server Architecture

![Server Game Loop](diagrams/server_game_loop.png)

The server is **authoritative**: it makes all game decisions. The diagram is non-exhaustive.

```
┌─────────────────────────────────────────────────┐
│              SERVER GAME LOOP (60 FPS)          │
├─────────────────────────────────────────────────┤
│                                                 │
│  1. RECEIVE player inputs from clients          │
│                                                 │
│  2. RUN game systems:                           │
│     • Process inputs → update player velocity   │
│     • Move all entities                         │
│     • Run enemy AI                              │
│     • Check collisions                          │
│     • Apply damage                              │
│     • Spawn new enemies (waves)                 │
│     • Check victory/defeat                      │
│                                                 │
│  3. SEND updates to all clients:                │
│     • Entity positions                          │
│     • New spawns                                │
│     • Deaths                                    │
│     • Score updates                             │
│                                                 │
└─────────────────────────────────────────────────┘
```

**Entity Lifecycle:**

![Entity Lifecycle](diagrams/entity_lifecycle.png)

**Key Server Classes:**

| Class | Responsibility |
|-------|---------------|
| `RTypeServer` | Main game loop, coordinates everything |
| `LobbyManager` | Handles rooms before game starts |
| `WaveManager` | Controls enemy spawn timing |
| `BehaviorRegistry` | Stores enemy AI behaviors |

### 5.2 Client Architecture

The client handles **display and user input**.

```
┌─────────────────────────────────────────────────┐
│              CLIENT GAME LOOP (60 FPS)          │
├─────────────────────────────────────────────────┤
│                                                 │
│  1. RECEIVE updates from server                 │
│     • Create new entities locally               │
│     • Update positions (with interpolation)     │
│     • Remove destroyed entities                 │
│                                                 │
│  2. CAPTURE user input                          │
│     • Keyboard: arrows + space                  │
│                                                 │
│  3. SEND input to server                        │
│                                                 │
│  4. RENDER the game                             │
│     • Background (scrolling)                    │
│     • All entities (players, enemies, missiles) │
│     • UI (score, health)                        │
│                                                 │
└─────────────────────────────────────────────────┘
```

**Key Client Classes:**

| Class | Responsibility |
|-------|---------------|
| `Client` | Main application, manages scenes |
| `SceneManager` | Switches between menu/game/results |
| `GameClient` | Handles network during gameplay |
| `EntityFactory` | Creates local entities from server data |

**Available Scenes:**
- `MainMenuScene` - Title screen
- `LobbyListScene` - Server browser
- `WaitingRoomScene` - Pre-game lobby
- `GameScene` - Active gameplay
- `GameResultScene` - Victory/Defeat screen

### 5.3 Network Protocol

The protocol is binary (not text like JSON) for performance.

**Packet Structure:**
```
┌──────────────────────────────────────────────┐
│ HEADER (19 bytes)                            │
├──────────────────────────────────────────────┤
│ Magic Number (4 bytes) - Always "RTYP"       │
│ Packet Type (1 byte)   - What kind of packet │
│ Payload Size (2 bytes) - Data length         │
│ Sequence (4 bytes)     - Packet order        │
│ Timestamp (4 bytes)    - When sent           │
│ Client ID (4 bytes)    - Who sent it         │
├──────────────────────────────────────────────┤
│ PAYLOAD (variable)                           │
│ The actual data (positions, health, etc.)    │
└──────────────────────────────────────────────┘
```

**Main Packet Types:**

| Type | Direction | Purpose |
|------|-----------|---------|
| `PLAYER_INPUT` | Client → Server | Send keyboard state |
| `ENTITY_SPAWN` | Server → Client | New entity created |
| `ENTITY_DESTROY` | Server → Client | Entity removed |
| `ENTITY_POSITION` | Server → Client | Position update |
| `ENTITY_HEALTH` | Server → Client | Health changed |
| `SCORE_UPDATE` | Server → Client | Score changed |
| `GAME_END` | Server → Client | Victory or defeat |

For complete protocol details, see [RFC_001_PROTOCOL.md](RFC_001_PROTOCOL.md).

### 5.4 Enemy Behavior System

Enemies use a **behavior pattern**. Each enemy type has its own behavior class.

| Behavior | Movement Pattern |
|----------|-----------------|
| `LinearBehavior` | Straight line (left to right) |
| `ZigzagBehavior` | Wave pattern (sine wave) |
| `ShooterBehavior` | Moves + shoots at player |
| `BossBehavior` | Complex multi-phase attacks |

The `BehaviorRegistry` maps entity types to behaviors:
- `ENEMY_BASIC` → `LinearBehavior`
- `ENEMY_FAST` → `ZigzagBehavior`
- `ENEMY_SHOOTER` → `ShooterBehavior`
- `ENEMY_BOSS` → `BossBehavior`

---

## 6. How To Add Features

### 6.1 Adding a New Component

**Goal:** Add a "Shield" component that absorbs damage.

**Steps:**

1. **Create the file** `Lib/Ecs/Components/Comp_Shield.hpp`
   - Define a struct with the data you need (durability, active state)

2. **Register the component** in server and client initialization
   - Call `registry.register_component<Shield>()` at startup

3. **Use it** by adding the component to entities
   - `registry.add_component(entity, Shield{100})`

**Files to modify:**
- `Lib/Ecs/Components/` - Create new component
- `R-type/Server/RTypeServer.cpp` - Register component
- `R-type/Client/GameClient.cpp` - Register component (if needed client-side)

### 6.2 Adding a New System

**Goal:** Create a shield recharge system.

**Steps:**

1. **Create the system file** `Lib/Ecs/Systems/Sys_ShieldRecharge.hpp`
   - Inherit from `ISystem`
   - Implement `tick_run(Registry &registry)`

2. **Implement the logic**
   - Get components: `registry.get_components<Shield>()`
   - Loop through entities
   - Check if component exists with `.has_value()`
   - Modify the data

3. **Add the system to the manager**
   - `registry.get_system_manager().add_system(shieldRecharge)`

**Files to modify:**
- `Lib/Ecs/Systems/` - Create new system
- `R-type/Server/RTypeServer.cpp` - Add system to server
- (or `R-type/Client/` if it's a client-side system)

### 6.3 Adding a New Enemy Type

**Goal:** Add a circular-moving enemy.

**Steps:**

1. **Add the entity type** in `PayloadTypes.hpp`
   - Add `ENEMY_CIRCLE = 25` to the enum

2. **Create the behavior** `R-type/Server/Game/Behaviors/CircleBehavior.hpp`
   - Inherit from `IBehavior`
   - Implement circular movement logic

3. **Register the behavior** in `BehaviorRegistry`
   - Map `ENEMY_CIRCLE` to `CircleBehavior`

4. **Add to wave data** in level files
   - Add enemy spawns with the new type

5. **Add sprite** on client side
   - Add sprite mapping in `EntityFactory`

**Files to modify:**
- `Lib/Network/Protocol/PayloadTypes.hpp` - Add type
- `R-type/Server/Game/Behaviors/` - Create behavior
- `R-type/Server/Game/BehaviorRegistry.cpp` - Register
- `R-type/Server/Assets/` - Level data
- `R-type/Client/EntityFactory.cpp` - Sprite mapping

### 6.4 Adding a New Packet Type

**Goal:** Add a packet for shield status updates.

**Steps:**

1. **Add the packet type** in `PacketType.hpp`
   - Add `SHIELD_UPDATE = 0x40`

2. **Define the payload** in `PayloadTypes.hpp`
   - Create a struct with the data fields

3. **Add builder function** in `PacketBuilder.hpp`
   - Create a static method to build the packet

4. **Add reader function** in `PacketReader.hpp`
   - Create a static method to parse the packet

5. **Handle the packet** in server/client
   - Add a case in the packet handler switch

**Files to modify:**
- `Lib/Network/Protocol/PacketType.hpp`
- `Lib/Network/Protocol/PayloadTypes.hpp`
- `Lib/Network/Protocol/PacketBuilder.hpp`
- `Lib/Network/Protocol/PacketReader.hpp`
- Server or Client packet handling code

### 6.5 Adding a New Scene (Client)

**Goal:** Add a credits screen.

**Steps:**

1. **Create the scene class** `R-type/Client/CreditsScene.hpp`
   - Inherit from `IScene`
   - Implement: `onEnter()`, `onExit()`, `update()`, `render()`

2. **Add scene transition logic**
   - Set `_shouldTransition = true` when leaving
   - Set `_nextScene` to the target scene

3. **Integrate with SceneManager**
   - Add the scene to the scene creation logic

**Files to modify:**
- `R-type/Client/` - Create new scene file
- `R-type/Client/SceneManager.cpp` - Handle scene creation

---

## 7. Contribution Guidelines

### Git Workflow

```
main ────────────────────────► (releases, stable)
  │
  └── dev ───────────────────► (integration branch)
        │
        ├── feat/xxx ─────► (new features)
        └── fix/xxx ──────► (bug fixes)
```

**Rules:**
- Never push directly to `main` or `dev`
- Create a branch from `dev` for your work
- Open a Pull Request when ready
- Get at least one review before merging

### Branch Naming

| Type | Format | Example |
|------|--------|---------|
| Feature | `feat/description` | `feat/add-shields` |
| BugFix | `fix/description` | `fix/collision-fix` |

### Commit Messages

Use this format:
```
type(scope): short description

Optional longer description
```

**Types:** `feat`, `fix`, `docs`, `refactor`, `test`, `chore`

**Examples:**
- `feat(ecs): add Shield component`
- `fix(network): correct packet parsing`
- `docs: update developer documentation`

### Code Style

Based on `.clang-format` (LLVM style):

| Rule | Convention |
|------|------------|
| Indentation | 4 spaces (no tabs) |
| Line length | Max 100 characters |
| Braces | Attach (same line) |
| Class names | PascalCase (`GameClient`) |
| Method names | camelCase (`spawnEntity`) |
| Private members | `_camelCase` (`_registry`) |
| Constants | SCREAMING_CASE (`MAX_PLAYERS`) |

### Pull Request Checklist

Before requesting a review:

- [ ] Code compiles without warnings
- [ ] All tests pass (`ctest`)
- [ ] Code follows style guidelines
- [ ] New features have tests
- [ ] Documentation updated if needed

---

## Quick Reference

### Key Files by Feature

| Feature | Key Files |
|---------|-----------|
| ECS Core | `Lib/Ecs/Registry/Registry.hpp`, `Lib/Ecs/includes/SparseArray.hpp` |
| Components | `Lib/Ecs/Components/Comp_*.hpp` |
| Systems | `Lib/Ecs/Systems/Sys_*.hpp` |
| Network | `Lib/Network/Interface/IClient.hpp`, `Lib/Network/Protocol/Packet.hpp` |
| Graphics | `Lib/Graphical/IGraphicalLibrary.hpp` |
| Server | `R-type/Server/RTypeServer.hpp` |
| Client | `R-type/Client/Client.hpp`, `R-type/Client/GameClient.hpp` |
| Enemy AI | `R-type/Server/Game/Behaviors/` |
| Waves | `R-type/Server/Game/WaveManager.hpp` |

---

## Related Documentation

| Document | Content |
|----------|---------|
| [RFC_001_PROTOCOL.md](RFC_001_PROTOCOL.md) | Network protocol specification (Markdown) |
| [RFC_001_PROTOCOL.txt](RFC_001_PROTOCOL.txt) | Network protocol specification (Text) |
| [TECHNICAL_AND_COMPARATIVE_STUDY.md](TECHNICAL_AND_COMPARATIVE_STUDY.md) | Why we chose these technologies |
| UML PDFs | Class diagrams for each library |

### Build Dependencies

![Build Dependencies](diagrams/build_dependencies.png)
