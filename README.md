# R-Type

A cross-platform implementation of the R-Type game using C++17 and SFML, featuring a custom ECS (Entity Component System) architecture.

## 🛠️ Supported Platforms

* **Windows 10/11** (MinGW w/ MSYS2)
* **Linux (Debian/Ubuntu)** (via `apt`)
* **Linux (Fedora/RHEL)** (via `dnf`)

## 🚀 Getting Started

### 1. Prerequisites
Ensure you have the following tools installed globally on your machine:
* **Git**
* **CMake** (Version 3.14+)
* **Make** (or `mingw32-make` on Windows)

### 2. Clone the Repository
It is crucial to clone using the `--recursive` flag to automatically download the **vcpkg** submodule.

```bash
git clone --recursive git@github.com:EpitechPGE3-2025/G-CPP-500-PAR-5-2-rtype-10.git
cd RType
```
Forgot the --recursive flag?
If you cloned the repo normally and the vcpkg folder is empty, run this command to fix it:

```bash
git submodule update --init --recursive
```

### 3. Install Dependencies
This project includes a smart Makefile that detects your OS and installs the necessary system libraries (SFML requirements, compilers, etc.).

```bash
make deps
```

### 4. Build the Project
Configure and compile the game in one step:

```bash
make re
```

### 📋 Make Command Reference (Linux)
The project utilizes a Universal Makefile to handle build automation across different operating systems.
```bash
| make deps | **First Setup.** Detects OS (Ubuntu vs Fedora) and installs system dependencies required for SFML.
| make config | Runs CMake generation using the Vcpkg toolchain. <br>• **Windows:** Uses `MinGW Makefiles`. <br>• **Linux:** Uses `Unix Makefiles`.
| make build | Compiles the source code and copies the binary to the root directory.
| make all | Runs config and build
| make run | Launches the game executable (`./RType` or `RType.exe`).
| make re | **Rebuild.** Performs a full clean, re-configuration, and fresh build. (Recommended after changing CMake files).
| make clean | Deletes the `build/` directory (removes all object files).
| make fclean | Performs `clean` AND removes the final executable from the root.
```
### 📋 Make Command Reference (Windows)
```bash
mingw32-make config
mingw32-make build
mingw32-make run
mingw32-make re
mingw32-make clean
mingw32-make fclean
mingw32-make all
```


### 🔧 Troubleshooting
"Toolchain file not found"
If CMake complains it cannot find vcpkg.cmake, your submodule is likely empty. Run:

```bash

git submodule update --init --recursive
./vcpkg/bootstrap-vcpkg.sh  # (On Linux/Mac)
./vcpkg/bootstrap-vcpkg.bat # (On Windows)
SFML Build Fails (Linux)
If the build fails while compiling SFML, you are likely missing system headers.

Run make deps again and ensure it completes successfully.

Run make fclean followed by make re to reset the cache.
```

## Technical Documentation

The complete network protocol (TCP/UDP) is documented in RFC-001.
You can view the technical specifications here:

📄 **[See the RFC-001 : Communication Protocols](Documentation/RFC_001_PROTOCOL.md)**
