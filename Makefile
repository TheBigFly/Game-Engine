NAME_RAW    = R-Type
BUILD_DIR   = build
VCPKG_CHAIN = vcpkg/scripts/buildsystems/vcpkg.cmake

DEPS_APT    = build-essential cmake git curl zip unzip tar pkg-config \
              libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
              libgl1-mesa-dev libfreetype6-dev libopenal-dev libflac-dev libvorbis-dev

DEPS_DNF    = gcc-c++ make cmake git curl zip unzip tar pkgconf-pkg-config \
              libX11-devel libXrandr-devel libXcursor-devel libXi-devel \
              systemd-devel mesa-libGL-devel freetype-devel \
              openal-soft-devel flac-devel libvorbis-devel

ifeq ($(OS),Windows_NT)
    NAME         = $(NAME_RAW).exe
    SNAME        = $(NAME_RAW)_Server.exe
    GEN          = "MinGW Makefiles"
    TRIPLET      = x64-mingw-dynamic
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic
    DEPS_CMD     = echo "On Windows, please ensure MinGW and CMake are installed manually."
else
    UNAME_S := $(shell uname -s)
    NAME    = $(NAME_RAW)
    GEN     = "Unix Makefiles"

    ifeq ($(UNAME_S),Darwin)
        # macOS
        UNAME_M := $(shell uname -m)
        ifeq ($(UNAME_M),arm64)
            TRIPLET      = arm64-osx
            HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=arm64-osx
        else
            TRIPLET      = x64-osx
            HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-osx
        endif
        DEPS_CMD = echo "On macOS, please ensure Xcode Command Line Tools are installed: xcode-select --install"
    else
        # Linux
        TRIPLET      = x64-linux
        HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-linux

        HAS_DNF := $(shell command -v dnf 2> /dev/null)

        ifdef HAS_DNF
            DEPS_CMD = sudo dnf install -y $(DEPS_DNF)
        else
            DEPS_CMD = sudo apt-get update && sudo apt-get install -y $(DEPS_APT)
        endif
    endif
endif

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
	./$(BUILD_DIR)/$(NAME)

serv:
	./$(BUILD_DIR)/Server/$(SNAME)

clean:
	cmake -E remove_directory $(BUILD_DIR)

fclean: clean
	cmake -E remove -f $(NAME)
	cmake -E remove -f $(NAME_RAW)_Server.exe
	cmake -E remove -f libRTypeECS.a
	cmake -E remove -f libRTypeNetworkLib.dll

re: fclean all

.PHONY: all config build run clean fclean re deps serv