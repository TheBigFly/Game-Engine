# 🚀 R-Type ECS

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![Graphics](https://img.shields.io/badge/SFML-3.x-green.svg)](https://www.sfml-dev.org/)

> A cross-platform implementation of the classic R-Type game, featuring a custom **Entity Component System (ECS)** architecture.

## 🎯 Project Purpose

This project is a multi-platform re-implementation of the classic arcade game **R-Type** using modern C++17 standards. Our main technical goal is to design an extensible and high-performance game architecture based on a custom **ECS (Entity Component System)**.

The ECS ensures clear and efficient management of game logic, network synchronization, and physics processing.

## 🛠️ Requirements & Supported Platforms

The project relies on **SFML** for graphics/audio and **Vcpkg** (included as a submodule) for C++ dependency management.

### Global Prerequisites

* **Git** (requires submodule support)
* **CMake** (Version 3.14+)
* **Make** (or `mingw32-make` on Windows)

### Supported Platforms

* **Windows 10/11** (MinGW w/ MSYS2)
* **Linux (Debian/Ubuntu)**
* **Linux (Fedora/RHEL)**

## 🚀 Quick-Start & Build Instructions

### 1. Clone (Recursive Clone Required)

It is **crucial** to use the `--recursive` flag to automatically download the **vcpkg** package manager, which manages the SFML library.

```bash
git clone --recursive git@github.com:EpitechPGE3-2025/G-CPP-500-PAR-5-2-rtype-10.git
```

Forgot the --recursive flag?If the vcpkg folder is empty, fix it by running:

```bash
git submodule update --init --recursive
```

#### 2. Setup and Build

The deps target automatically handles the installation of required system libraries (like SFML dependencies) based on your OS. The re (rebuild) target configures and compiles the project in one step. These commands are meant to be run in the project's root.

#### 1. Install system prerequisites (e.g., libsfml-dev on Ubuntu)

```bash
make deps
```

#### 2. Configure and compile the project (recommended for the first build)

```bash
make re
```

#### 3. Launch the server

Must be done on a different terminal/console

```bash
make serv
```

#### 4. Launch the game

```bash
make run
```

For Windows you can also launch the .exe from build's root and in the Server folder.

### 3.📋 Make Command Reference

The Universal Makefile is designed to manage the build process across all supported operating systems.

First Setup. Detects OS and installs necessary system dependencies (SFML requirements). These commands are to be done in the project's root.

```bash
make deps
```

Full Rebuild. Cleans, reconfigures (using CMake via Vcpkg), and recompiles the project.

```bash
make re
```

Launches the game executable (./RType or RType.exe):

```bash
make run
```

Executes CMake generation using the Vcpkg toolchain:

```bash
make config
```

Deletes the build/ directory (removes all object files):

```bash
make clean
```

Performs clean and removes the final executable from the root directory:

```bash
make fclean
```

#### ⚠️ Windows Users: Remember to replace make with mingw32-make within your MSYS2 environment

## 🔧 Troubleshooting"Toolchain file not found"

### Your vcpkg submodule is likely empty

Run:

```bash
git submodule update --init --recursive 
```

and then execute the appropriate vcpkg bootstrap script (./vcpkg/bootstrap-vcpkg.sh or .bat).

### SFML Build Fails (Linux)

You might be missing system headers. Ensure make deps ran successfully, then run make fclean followed by make re to reset the cache.

### Technical Documentation

The complete network protocol (TCP/UDP) is documented in RFC-001.

You can view the technical specifications here:
📄 **[See the Developer documentation](Documentation/DEVELOPER_DOCUMENTATION.md)**

📄 **[See the RFC-001 : Communication Protocols](Documentation/RFC_001_PROTOCOL.md)**

or the txt version here:
📄 **[See the RFC-001 (TEXT) : Communication Protocols](Documentation/RFC_001_PROTOCOL.txt)**

📄 **[See the Technical and comparative study](Documentation/TECHNICAL_AND_COMPARATIVE_STUDY.md)**

### Authors & Contacts

This project is developed by Team "Les 80%".

- [Eun Seong KOH](https://github.com/Jeskoh)
- [Yann ZEGGOUR--GERARD](https://github.com/TheBigFly)
- [Aymen ABID](https://github.com/AymenAbid75)
- [Raoul BARDINET](https://github.com/RaoulBardinet)
- [Achille LELOUP](https://github.com/BebeTomato)
- [Aurélien DELAS](https://github.com/BoBoZcloque)
