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

### 2. Make commands
make
    all: config build

    deps:
	    @echo "Installing System Dependencies..."
	    $(DEPS_CMD)

    config:
	    cmake -S . -B $(BUILD_DIR) -G $(GEN) \
		    -DCMAKE_TOOLCHAIN_FILE=$(VCPKG_CHAIN) \
		    -DVCPKG_TARGET_TRIPLET=$(TRIPLET) \
		    $(HOST_TRIPLET)

    build:
	    cmake --build $(BUILD_DIR)
	    cmake -E copy $(BUILD_DIR)/$(NAME) .

    run:
	    ./$(NAME)

    clean:
	    cmake -E remove_directory $(BUILD_DIR)

    fclean: clean
	    cmake -E remove -f $(NAME)

    re: fclean all