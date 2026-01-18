#  R-Type & Bomberman ECS Engine

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![Graphics](https://img.shields.io/badge/SFML-3.x-green.svg)](https://www.sfml-dev.org/)

> A cross-platform game engine featuring a custom **Entity Component System (ECS)**, powering networked implementations of **R-Type** and **Bomberman**.

## 1.  Project Purpose

This project is a multi-platform game engine developed using modern C++17 standards. Our main technical goal is to design an extensible and high-performance architecture based on a custom **ECS (Entity Component System)**.

The engine currently powers two distinct networked games:
1.  **R-Type**: A classic horizontal scrolling shooter.
2.  **Bomberman**: A strategic grid-based multiplayer game.

The ECS ensures clear and efficient management of game logic, network synchronization via a binary protocol, and physics processing.

![Rtype screen](/Documentation/rtype.png)
![Bomber screen](/Documentation/bomber.png)

## 2.  Dependencies

The project relies on **SFML** for graphics/audio and **Vcpkg** (included as a submodule) for C++ dependency management.

### System Libraries
The `make deps` command attempts to install these automatically.

* **Debian/Ubuntu:** `libx11-dev`, `libxrandr-dev`, `libxcursor-dev`, `libxi-dev`, `libudev-dev`, `libgl1-mesa-dev`, `libfreetype6-dev`, `libopenal-dev`, `libflac-dev`, `libvorbis-dev`.
* **Fedora/RHEL:** `libX11-devel`, `libXrandr-devel`, `libXcursor-devel`, `libXi-devel`, `systemd-devel`, `mesa-libGL-devel`, `freetype-devel`, `openal-soft-devel`.
* **macOS:** `cmake`, `pkg-config` (via Homebrew).

## 3.  Requirements

* **Git** (requires submodule support)
* **CMake** (Version 3.14+)
* **Make** (or `mingw32-make` on Windows)
* **Clang** (Optional, required for `make style` / `clang-format`)

## 4.  Supported Platforms

The build system automatically detects the OS and configures the toolchain accordingly.

* **Windows 10/11** (MinGW w/ MSYS2)
* **Linux** (Debian/Ubuntu, Fedora/RHEL)
* **macOS** (x64 & arm64/Apple Silicon)

## 5.  Build & Usage Instructions

### 1. Clone (Recursive Clone Required)

It is **crucial** to use the `--recursive` flag to automatically download the **vcpkg** package manager.

```bash
git clone --recursive git@github.com:EpitechPGE3-2025/G-CPP-500-PAR-5-2-rtype-10.git
```

If the `vcpkg` folder is empty, fix it by running:

```bash
git submodule update --init --recursive

```

### 2. Setup and Build

These commands should be run in the project's root.

**Install system prerequisites:**
(Detects OS and installs libsfml-dev equivalents)

```bash
make deps

```

**Full Rebuild:**
(Configures CMake via Vcpkg and compiles all executables)

```bash
make re

```

### 3. Launching Games

Unlike previous versions, there are now separate targets for R-Type and Bomberman.

####  R-Type

* **Server:**
```bash
make rtype_server

```


* **Client:**
```bash
make rtype_run

```



####  Bomberman

* **Server:**
```bash
make bomb_server

```


* **Client:**
```bash
make bomb_run

```



**Note for Windows Users:** Replace `make` with `mingw32-make` in your MSYS2 environment.

### 4. Development Commands

* **Run Tests:** `make tests_run` (Configures and builds tests).
* **Coverage:** `make coverage` (Generates `coverage.html`).
* **Format Code:** `make style` (Applies Clang-Format).
* **Clean:** `make fclean` (Removes build directory and binaries).

## 6. Accessibility Requirements

To ensure the game is enjoyable for everyone, the engine implements specific accessibility features:

* **Physical & Motor Disabilities:**
* **Input Mapping:** The engine supports remapping of keys to accommodate different input devices or motor limitations. Touch mapping logic is included for compatible interfaces.


* **Visual Disabilities:**
* **Color Blindness:** Visual assets and UI elements are designed with distinct shapes and high contrast to ensure readability independent of color perception.

![Dalto screen](/Documentation/dalto.png)


## 7. Useful Links

* 📄 **[Developer Documentation](Documentation/DEVELOPER_DOCUMENTATION.md)**
* 📄 **[RFC-001: Communication Protocols .md](Documentation/RFC_001_PROTOCOL.md)**
* 📄 **[RFC-001: Communication Protocols .txt](Documentation/RFC_001_PROTOCOL.txt)**
* 📄 **[Technical and Comparative Study](Documentation/TECHNICAL_AND_COMPARATIVE_STUDY.md)**

## 8. Authors & Contacts

This project is developed by Team "Les 80%".

* [Eun Seong KOH](https://github.com/Jeskoh)
* [Yann ZEGGOUR--GERARD](https://github.com/TheBigFly)
* [Aymen ABID](https://github.com/AymenAbid75)
* [Raoul BARDINET](https://github.com/RaoulBardinet)
* [Achille LELOUP](https://github.com/BebeTomato)
* [Aurélien DELAS](https://github.com/BoBoZcloque)