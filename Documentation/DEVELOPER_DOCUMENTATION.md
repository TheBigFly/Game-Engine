# R-Type Developer Documentation

## 1\. Architectural Overview

The R-Type project is built upon a modular architecture designed to separate game logic (ECS), network communication (Network Lib), and rendering (Graphical Lib). This separation ensures that the Server runs purely on logic and networking, while the Client handles rendering and input interpolation.

The codebase is organized into three primary independent libraries:

1.  **ECS (Entity Component System):** The core game engine.
2.  **Network:** An encapsulation of Asio for TCP/UDP communication.
3.  **Graphical:** An abstraction layer over SFML 3.0.

-----

## 2\. Core Systems & Libraries

### 2.1. ECS (Entity Component System)

**Location:** `Ecs/` | **UML:** [See UML\_ECS.pdf](Documentation/UML_ECS.pdf)

The ECS is the backbone of the game logic. It moves away from Object-Oriented inheritance in favor of data-oriented design (Composition).

  * **Registry (`Registry.hpp`):** The manager class. [cite_start]It creates entities, holds component arrays (Sparse Arrays), and runs systems. It is the "God object" of the ECS.
  * [cite_start]**Entity (`Entity_Manager.hpp`):** A simple ID (`size_t`). It has no data or logic itself; it is merely an index used to map components together.
  * **Component (`Ecs/Components/`):** Pure data structures (structs). They contain **no logic**.
      * [cite_start]*Examples:* `Position`, `Velocity`, `Health`, `NetworkId`.
  * **System (`Ecs/Systems/`):** The logic. [cite_start]Systems inherit from `ISystem`. [cite_start]They iterate over the Registry, select entities possessing specific Components, and modify the data.
      * *Examples:* `Sys_Movement` updates position based on velocity; [cite_start]`Sys_Collision` checks AABB overlaps.

#### How to add a new feature (e.g., Gravity):

1.  **Create Component:** Create `Comp_Gravity.hpp` containing `float force;`.
2.  [cite_start]**Register:** In `GameClient::registerEcsComponents` and `RTypeServer::registerComponents`, add `_registry.register_component<Gravity>();`.
3.  **Create System:** Create `Sys_Gravity.cpp` that iterates over entities with `Position` and `Gravity`, modifying the Y position.
4.  [cite_start]**Add System:** Add the system to the manager in the Server/Client initialization.

-----

### 2.2. Network Library

**Location:** `Network/` | **UML:** [See UML\_Network\_Lib.pdf](Documentation/UML_Network_Lib.pdf) | **Protocol:** [See RFC\_001\_PROTOCOL.md](Documentation/RFC_001_PROTOCOL.md) [See RFC\_001\_PROTOCOL.txt](Documentation/RFC_001_PROTOCOL.txt)

[cite_start]The Network library encapsulates **Asio** to provide a unified interface for server/client communication.

  * **Transport Layer:**
      * [cite_start]**TCP (`ITcpClient`/`ITcpServer`):** Used for the **Lobby Phase** (Reliable). [cite_start]Handles creating rooms, chatting, and player slots.
      * [cite_start]**UDP (`IClient`/`IServer`):** Used for the **Game Phase** (Fast/Unreliable). [cite_start]Handles real-time position updates and inputs.
  * **Serialization:**
      * [cite_start]We use a binary serialization approach via the `Packet` class (`Network/Protocol/Packet.hpp`).
      * [cite_start]**PacketBuilder:** Helper functions to construct standardized packets (Connect, Input, Spawn).
      * **PacketReader:** Helper functions to safely extract data from packets.

> **Note:** The protocol is strictly defined in **RFC-001**. [cite_start]Always check the RFC before adding new packet types to ensure byte alignment and header consistency.

-----

### 2.3. Graphical Library

**Location:** `Client/Graphical/` | **UML:** [See UML\_Graphical.pdf](Documentation/UML_Graphical.pdf)

This library provides an abstraction over **SFML 3.0**. [cite_start]The game logic never calls SFML directly; it calls the `IGraphicalLibrary` interface.

  * [cite_start]**IGraphicalLibrary:** The pure virtual interface defining methods like `drawSprite`, `drawText`, `pollEvents`, and `isBeingPressed`.
  * [cite_start]**GraphicalLibrary:** The concrete implementation using SFML.
  * **DrawableTextures:** Manages texture loading and sprite generation.

-----

## 3\. Workflow & Contribution Guidelines

### Git Flow & Branching

We follow a strict branching model to maintain stability:

  * **`main`**: **Production/Release**. This branch must always compile and run without critical bugs.
  * **`dev`**: **Pre-release/Integration**. All features are merged here first.
  * **`name-of-feature`**: **Development**. Create a new branch from `dev` for every task (e.g., `feature/add-missiles`).
  * **`bug-name`**: For bug fixes.

**Pull Requests:** Do not push directly to `main` or `dev`. Open a PR, request a review, and ensure the CI passes.

### Coding Style

We adhere to the **LLVM** coding style enforced by **clang-format**.

  * **Indentation:** 4 spaces.
  * **Braces:** K\&R style (opening brace on the same line for functions/control structures).
  * **Naming:**
      * Classes: `PascalCase`
      * Methods/Variables: `camelCase`
      * Private members: `_camelCase` (underscore prefix).
  * **File Structure:** `.hpp` for headers, `.cpp` for implementation.

### Project Management

We use the **GitHub Project Board** to track progress.

1.  Move your task to "In Progress" when you start.
2.  When the PR is open move to "Done" only after the merge.

-----

## 4\. Tutorial: Creating Features & The Game Loop

This section guides you through adding a new feature (Gravity) by creating a **Component**, a **System**, and integrating them into the **Registry** within a basic window loop.

### 4.1. Step 1: Create a Component

**Pattern:** Components are simple structs containing data only. [cite_start]They must be defined in the `ecs::component` namespace.

Create `Comp_Gravity.hpp`:

```cpp
#ifndef COMP_GRAVITY_HPP
#define COMP_GRAVITY_HPP

namespace ecs {
    namespace component {
        struct Gravity {
            float force;

            // Always provide a default constructor
            Gravity(float _force = 9.8f) : force(_force) {}
        };
    }
}
#endif
```

### 4.2. Step 2: Create a System

[cite_start]**Pattern:** Systems must inherit from `ISystem`, implement `tick_run`, and be defined in the `ecs::system` namespace. [cite_start]They manipulate data by accessing the Registry.

Create `Sys_Gravity.hpp`:

```cpp
#ifndef SYS_GRAVITY_HPP
#define SYS_GRAVITY_HPP

#include "ISystem.hpp"
#include "Registry.hpp"

namespace ecs {
    namespace system {
        class GravitySystem : public ISystem {
        public:
            void tick_run(Registry &registry) override;
        };
    }
}
#endif
```

Create `Sys_Gravity.cpp`:

```cpp
#include "Sys_Gravity.hpp"
#include "../Components/Comp_Velocity.hpp"
#include "Comp_Gravity.hpp" // Your new component

namespace ecs {
    namespace system {
        void GravitySystem::tick_run(Registry &registry) {
            [cite_start]// 1. Access component arrays from the registry 
            auto &velocities = registry.get_components<component::Velocity>();
            auto &gravities = registry.get_components<component::Gravity>();

            // 2. Iterate through entities to find those matching the signature
            for (size_t i = 0; i < velocities.size() && i < gravities.size(); ++i) {
                // 3. Check if the entity possesses both components (Sparse Array check)
                if (velocities[i].has_value() && gravities[i].has_value()) {
                    
                    // 4. Modify data
                    auto &vel = velocities[i].value();
                    auto &grav = gravities[i].value();

                    vel.y += grav.force * 0.016f; // Simple Euler integration
                }
            }
        }
    }
}
```

### 4.3. Step 3: Registration & The Window Loop

**Pattern:** The `Registry` manages entities and systems. [cite_start]The `GraphicalLibrary` abstraction handles the window and event polling.

Here is how to wire it all together in `main.cpp`:

```cpp
#include "Registry.hpp"
#include "GraphicalLibrary.hpp"
#include "Sys_Gravity.hpp"
#include "Sys_Movement.hpp"
// ... include other components

int main() {
    [cite_start]// 1. Initialize Graphical Library 
    graphical_rtype::GraphicalLibrary lib;
    lib.createWindow(800, 600, "R-Type Tutorial");

    [cite_start]// 2. Initialize ECS Registry 
    Registry registry;

    [cite_start]// 3. Register Components (Crucial: ECS crashes if components aren't registered) 
    registry.register_component<ecs::component::Position>();
    registry.register_component<ecs::component::Velocity>();
    registry.register_component<ecs::component::Gravity>(); // Our new component

    [cite_start]// 4. Add Systems to Manager 
    // Systems run in the order they are added.
    registry.get_system_manager().add_system(std::make_shared<ecs::system::GravitySystem>());
    registry.get_system_manager().add_system(std::make_shared<ecs::system::Movement>());

    [cite_start]// 5. Spawn an Entity 
    size_t player = registry.spawn_entity();
    
    [cite_start]// 6. Add Components to Entity 
    registry.add_component(player, ecs::component::Position(400, 0));
    registry.add_component(player, ecs::component::Velocity(0, 0));
    registry.add_component(player, ecs::component::Gravity(20.0f));

    // 7. The Game Loop
    while (lib.isOpen()) {
        // A. Input / Events
        lib.pollEvents(); [cite_start]// Handles window closing 

        // B. Logic (Run all ECS systems)
        // This calls tick_run() on GravitySystem, then Movement, etc.
        [cite_start]registry.get_system_manager().run(registry); 

        // C. Rendering
        lib.clearWindow();
        // (Assuming a RenderSystem exists and is added to manager)
        // registry.get_system_manager().run_render_systems(registry); 
        lib.display_game_window();
    }

    return 0;
}
```

### Key Takeaways for Implementation:

  * [cite_start]**Sparse Arrays:** Always check `.has_value()` when iterating components. The index `i` represents the Entity ID.
  * **System Order:** Logic systems (Input, Physics) should be added before Render systems.
  * **Data-Driven:** Keep logic out of Components and data out of Systems.

-----

## 5\. Network Library Usage Guide

This guide provides a practical overview of how to integrate the **R-Type Network Library** into your application. The library encapsulates Boost.Asio to provide both UDP (Game Loop) and TCP (Lobby) communication through a unified interface.

### 5.1. Initialization & Factory Pattern

Do not instantiate `AsioClient` or `AsioServer` directly. [cite_start]Instead, use the **Factory Pattern** provided by the library to ensure abstraction.

**Required Include:**

```cpp
#include "Network/Asio/AsioNetworkFactory.hpp"
```

**Implementation:**

```cpp
// 1. Create the Factory
[cite_start]auto factory = std::make_unique<network::AsioNetworkFactory>(); 

// 2. Create a UDP Client (For Game Logic)
[cite_start]std::unique_ptr<network::IClient> udpClient = factory->createClient(); 

// OR Create a UDP Server
[cite_start]std::unique_ptr<network::IServer> udpServer = factory->createServer(); 

// OR Create TCP components (For Lobby)
[cite_start]std::unique_ptr<network::ITcpClient> tcpClient = factory->createTcpClient(); 
```

### 5.2. The Protocol: Working with Packets

[cite_start]The library uses a specific `Packet` structure with a header (Magic Number, Type, Sequence, etc.) and a dynamic payload.

#### Constructing Packets (Sending)

Use the `PacketBuilder` class to create standard packets easily. This ensures types are serialized correctly.

**Include:** `Network/Protocol/PacketBuilder.hpp`

```cpp
// Example: Creating a Player Input Packet
auto packet = network::PacketBuilder::playerInput(
    1,      // playerId
    -1,     // moveX (Left)
    0,      // moveY
    true,   // shoot
    100     // sequence number
);

// Example: Sending the packet
[cite_start]client->send(packet); 
```

#### Reading Packets (Receiving)

Use the `PacketReader` class to deserialize payloads safely.

**Include:** `Network/Protocol/PacketReader.hpp`

```cpp
void onPacketReceived(const network::Packet& packet) {
    // 1. Check the packet type
    if (packet.getType() == network::PacketType::PLAYER_INPUT) {
        
        // 2. Deserialize using the Reader
        // This copies data from the packet payload into a struct
        auto inputData = network::PacketReader::readPlayerInput(const_cast<network::Packet&>(packet));
        
        std::cout << "Player " << (int)inputData.playerId << " shot: " << inputData.shoot << std::endl;
    }
}
```

### 5.3. Client Implementation (UDP)

The Client interface (`IClient`) is non-blocking. [cite_start]You must poll it periodically to process network events.

**Key Methods:**

  * [cite_start]`connect(host, port)`: Starts the handshake.
  * [cite_start]`onReceive(callback)`: Registers a lambda to handle incoming data.
  * [cite_start]`poll()`: Must be called in your game loop.

**Code Example:**

```cpp
void runClient() {
    network::AsioNetworkFactory factory;
    auto client = factory.createClient();

    // 1. Setup Callbacks BEFORE connecting
    client->onReceive([](const network::Packet& packet) {
        std::cout << "Received packet type: " << (int)packet.getType() << std::endl;
    [cite_start]}); 

    client->onConnect([]() {
        std::cout << "Connected to server!" << std::endl;
    [cite_start]}); 

    // 2. Connect
    [cite_start]client->connect("127.0.0.1", 4242); 

    // 3. Game Loop
    while (true) {
        // ESSENTIAL: Process network events (receives data, triggers callbacks)
        [cite_start]client->poll(); 
        
        // Your Game Logic Here...
    }
}
```

### 5.4. Server Implementation (UDP)

[cite_start]The Server interface (`IServer`) manages multiple clients via `ClientId` (uint32\_t).

**Key Methods:**

  * [cite_start]`start(port)`: Opens the socket.
  * [cite_start]`broadcast(packet)`: Sends data to all connected clients.
  * [cite_start]`send(clientId, packet)`: Sends data to a specific client.

**Code Example:**

```cpp
void runServer() {
    network::AsioNetworkFactory factory;
    auto server = factory.createServer();

    // 1. Handle incoming data
    server->onReceive([&](network::ClientId id, const network::Packet& packet) {
        std::cout << "Client " << id << " sent a packet." << std::endl;
        
        // Example: Pong back to the specific client
        if (packet.getType() == network::PacketType::PING) {
             auto pong = network::PacketBuilder::pong(...);
             [cite_start]server->send(id, pong); 
        }
    [cite_start]}); 

    // 2. Handle connections
    server->onConnect([](network::ClientId id) {
        std::cout << "New client: " << id << std::endl;
    [cite_start]}); 

    // 3. Start listening
    [cite_start]server->start(4242); 

    // 4. Server Loop
    while (server->isRunning()) {
        [cite_start]server->poll(); 
    }
}
```

### 5.5. TCP Implementation (Lobby)

For the Lobby phase (chat, room creation), use the `ITcpClient` and `ITcpServer`. [cite_start]These work with `std::vector<uint8_t>` or specific Lobby Protocol payloads rather than the Game Packet structure.

  * [cite_start]**TCP Client:** Uses `send(vector<uint8_t>)` and receives vectors via callback.
  * [cite_start]**TCP Server:** Manages `TcpClientId` and creates `ClientSession` objects internally to handle persistent connections.

### ⚠️ Important Notes

1.  [cite_start]**Endianness:** The library handles serialization, but the Protocol definition specifies that multi-byte types are usually Big-Endian for TCP and Little-Endian for UDP (check `LobbyTypes.hpp` vs `Packet.hpp`).
2.  **Thread Safety:** The `poll()` method is not thread-safe by default. Ensure you call it from the main thread or handle synchronization if using a multi-threaded architecture.
3.  [cite_start]**Packet Magic:** Every UDP packet is validated against a Magic Number (`0x52545950` - "RTYP") automatically during deserialization. If the magic number doesn't match, the packet is discarded/throws an error.