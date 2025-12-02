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
It is crucial to clone recursively to ensure **vcpkg** is downloaded correctly.

```bash
git clone --recursive [https://github.com/your-username/RType.git](https://github.com/your-username/RType.git)
cd R-Type