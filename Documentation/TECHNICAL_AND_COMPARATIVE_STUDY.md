# Technical and Comparative Study: R-Type Project

## 1. Introduction

This document details the technical rationale behind the architectural and technological choices made for the R-Type project. The selection process prioritized **performance** (crucial for a real-time "Shoot 'em up"), **cross-platform compatibility**, and **maintainability**. We conducted a comparative analysis against industry alternatives to justify the use of **C++**, **Asio**, **SFML**, and a custom **ECS (Entity Component System)**.

---

## 2. Programming Language: C++ (C++17 Standard)

### Choice: C++17

We selected C++17 as the core language for both Client and Server applications.

### Comparative Analysis

* **Vs. Java / C#:** Managed languages like Java or C# often abstract memory layout, placing objects arbitrarily in the heap. C++ provides **Direct Memory Layout Control** and value semantics. This allows us to enforce **Data Locality** (keeping data contiguous in memory), which is critical for maximizing CPU cache hits in our ECS architecture. In a high-performance game loop, this prevents the cache-miss bottlenecks common in languages that rely heavily on indirect references and pointers.
* **Vs. C:** While C provides low-level control, it lacks the zero-cost abstractions required for a complex architecture like ECS. C++ Templates (used heavily in our `Registry` and `SparseArray` classes) allow us to write generic, reusable code without the runtime overhead of `void*` casting or virtual table lookups found in other paradigms.
* **Vs. Rust:** While Rust offers memory safety guarantees, the C++ ecosystem (specifically libraries like Asio and SFML) is more mature and aligned with standard game industry practices. C++17 specifically introduces features like `std::optional` and `std::any`, which we utilized to modernize our codebase and reduce null-pointer exceptions.

**Conclusion:** C++ provides the necessary balance of raw hardware access and high-level abstraction mechanisms required for a performant ECS and networking engine.

---

## 3. Graphics Library: SFML (Simple and Fast Multimedia Library)

### Choice: SFML 3.0 (encapsulated via `IGraphicalLibrary`)

We utilize SFML for rendering, window management, and input handling, abstracted behind a custom `IGraphicalLibrary` interface.

### Comparative Analysis

* **Vs. SDL2:** SDL2 is a C-based library. Using it in a modern C++ project requires writing extensive wrapper classes to manage resource lifecycles (RAII). SFML is natively C++, meaning textures, windows, and events naturally follow C++ scoping rules, reducing development time and memory leak risks.
* **Vs. OpenGL / Vulkan:** Writing a renderer from scratch using raw graphics APIs is overly complex for a 2D sprite-based game. SFML provides hardware-accelerated 2D rendering out-of-the-box, allowing us to focus on game logic rather than shader pipeline management.
* **Architecture Relevance:** By wrapping SFML in an interface (`IGraphicalLibrary`), we adhere to the **Dependency Inversion Principle**. This allows the game logic to remain agnostic of the specific rendering implementation, making it theoretically possible to swap SFML for a headless renderer (for server-side simulation) without changing core logic.

---

## 4. Networking Library: Asio

### Choice: Asio (Standalone)

We employ Asio to manage asynchronous TCP (Lobby) and UDP (Game Loop) communication.

### Comparative Analysis

* **Vs. Raw BSD Sockets:** Using raw sockets requires writing platform-specific code for Windows (`Winsock`) vs. Linux (BSD sockets). Asio abstracts these differences, providing a unified, cross-platform interface.
* **Vs. Synchronous Networking:** Standard blocking sockets would require a thread-per-client model, which scales poorly. Asio uses the **Proactor Pattern** (asynchronous event-driven I/O). This allows our single-threaded server loop to handle multiple clients and packets efficiently without blocking the game simulation.
* **Protocol Flexibility:** Asio seamlessly handles both TCP and UDP within the same `io_context`, simplifying the implementation of our dual-protocol architecture (TCP for reliable lobby management, UDP for real-time entity synchronization).

---

## 5. Algorithms and Data Structures

### 5.1. Entity Component System (ECS)

Instead of standard Object-Oriented Programming (OOP), we implemented a custom ECS.

* **Design Pattern:** **Composition over Inheritance**. In OOP, a `Player` might inherit from `Ship` -> `Movable` -> `Object`. This creates a rigid "Diamond Problem" hierarchy. In our ECS, a Player is simply an ID (Entity) tagged with `Position`, `Velocity`, and `Controllable` components.
* **Data Structure: Sparse Sets (Sparse Arrays):**
* *Why:* We need O(1) access to components by Entity ID, but using a standard `std::vector` would waste huge amounts of memory for empty slots (sparse data). `std::map` saves memory but has O(log n) access time, which is too slow for 60Hz updates.
* *Selection:* We implemented a **Sparse Array**. It uses a dense vector to pack components tightly in memory (cache locality) and a sparse vector to map Entity IDs to dense indices. This provides **O(1) access** and **cache-friendly iteration**, significantly outperforming standard polymorphic pointers.



### 5.2. Network Serialization

* **Algorithm:** Binary Serialization (via `PacketBuilder` and `PacketReader`).
* **Justification:** We chose tightly packed binary structs (`#pragma pack(push, 1)`) over text formats like JSON or XML.
* *Bandwidth:* A JSON position update `{"x": 100, "y": 200}` takes ~20 bytes. Our binary struct takes 8 bytes (two floats) plus a minimal header. This reduction is critical for maintaining the target 60Hz tick rate over UDP.
* *Endianness:* We explicitly handle Endianness (Big-Endian for TCP headers) to ensure compatibility across different CPU architectures (e.g., x86 Client vs ARM Server).



---

## 6. Storage and Persistence

Given the ephemeral nature of an arcade session, "Storage" in R-Type refers primarily to **Asset Loading** and **Network State persistence**.

* **Asset Management:** We use a resource management pattern (via `DrawableTextures`) to load sprites from disk into GPU memory once and reuse references. This minimizes disk I/O latency during gameplay.
* **Reliability Constraint:** For the Lobby phase, we use **TCP** because packet loss is unacceptable (e.g., failing to join a room). For the Game phase, we accept the "storage" unreliability of **UDP** (packet loss) in exchange for speed, mitigating it with state correction algorithms (interpolating between snapshots) rather than re-requesting old data.

---

## 7. Security and Integrity

### 7.1. Memory Safety

C++ is vulnerable to buffer overflows and dangling pointers. We mitigated this by enforcing **Modern C++ standards**:

* **Smart Pointers:** Usage of `std::shared_ptr` and `std::unique_ptr` ensures automatic memory deallocation, preventing memory leaks that could crash the server over long sessions.
* **Container Safety:** Our `SparseArray` implementation includes bounds checking (`throw std::out_of_range`) to prevent accessing invalid memory regions.

### 7.2. Network Integrity and Stability

To mitigate the inherent unreliability of UDP, we implemented three key mechanisms to ensure the integrity of the game simulation and consistency between Client and Server.

* **Discarding Out-of-Order Packets (Jitter Prevention):**
* *Problem:* UDP packets may arrive in a different order than they were sent. Processing an older packet after a newer one causes entities to "snap" back and forth, breaking simulation integrity.
* *Solution:* We implemented sequence tracking. On the Client, we compare the incoming sequence number with the last processed one. If the incoming sequence is inferior to the last one, the packet is ignored. Similarly, the Server tracks the last player input sequence to ignore delayed or replayed input commands.


* **Client-Side Entity Interpolation (Visual Integrity):**
* *Problem:* Direct updates tied to network ticks cause choppy movement (teleporting) if packets are lost or delayed.
* *Solution:* We decoupled the logical position from the visual position. We introduced a `TargetPosition` component. In `GameClient::handleEntityPosition`, we now buffer the received data (`data.x`, `data.y`) into this target component instead of snapping instantly. The `GameClient::update` loop then linearly interpolates (Lerp) the entity's visual position toward the target using `deltaTime`. This ensures the simulation remains visually consistent and smooth regardless of network jitter.


* **Packet Aggregation / Snapshotting (Transmission Integrity):**
* *Problem:* Broadcasting individual entity positions (iterating via `Sys_NetworkSync`) generates excessive system calls and UDP headers, increasing CPU overhead and fragmentation risk.
* *Solution:* We moved to a **Snapshot** model. The Server (`NetworkSync::tick_run`) now aggregates all entity positions into a single `WorldUpdate` packet vector. This bulk packet is sent once per tick. The Client (`GameClient::onUdpReceive`) parses this aggregated payload in a single pass. This ensures that the "Game World" state arrives as a coherent unit, preserving the integrity of the frame data and reducing bandwidth overhead.