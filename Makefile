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
    STYLE_CMD = powershell -Command "Get-ChildItem -Recurse -Path . -Include *.cpp,*.hpp,*.h,*.c | Where-Object { $$_.FullName -notmatch 'build|vcpkg|.git|.cache' } | ForEach-Object { echo \"Formatting $$($$_.Name)\"; & 'C:\Program Files\LLVM\bin\clang-format.exe' -i -style=file $$_.FullName }"
    CHECK_CMD = powershell -Command "Get-ChildItem -Recurse -Path . -Include *.cpp,*.hpp,*.h,*.c | Where-Object { $$_.FullName -notmatch 'build|vcpkg|.git|.cache' } | ForEach-Object { & 'C:\Program Files\LLVM\bin\clang-format.exe' --dry-run --Werror -style=file $$_.FullName }"
else
    STYLE_EXT    = \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" -o -name "*.c" \)
    STYLE_IGNORE = -not -path "./build/*" -not -path "./vcpkg/*" -not -path "./.git/*" -not -path "./.cache/*"    
    STYLE_CMD    = find . -type f $(STYLE_EXT) $(STYLE_IGNORE) | xargs $(CLANG_BIN) -i -style=file
    CHECK_CMD    = find . -type f $(STYLE_EXT) $(STYLE_IGNORE) | xargs $(CLANG_BIN) --dry-run --Werror -style=file
endif

ifeq ($(OS),Windows_NT)
    NAME         = $(NAME_RAW).exe
    SNAME        = $(NAME_RAW)_Server.exe
    GEN          = "MinGW Makefiles"
    TRIPLET      = x64-mingw-dynamic
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic
    DEPS_CMD     = echo "On Windows, please ensure MinGW and CMake are installed manually."
    CLANG_BIN    = clang-format
else
    UNAME_S := $(shell uname -s)

    ifeq ($(UNAME_S),Darwin)
        $(error macOS is not supported. Please use Windows or Linux.)
    endif

    NAME         = $(NAME_RAW)
    SNAME        = $(NAME_RAW)_Server
    GEN          = "Unix Makefiles"
    TRIPLET      = x64-linux
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-linux
    CLANG_BIN    = clang-format

    HAS_DNF := $(shell command -v dnf 2> /dev/null)
    ifdef HAS_DNF
        DEPS_CMD = sudo dnf install -y $(DEPS_DNF)
    else
        DEPS_CMD = sudo apt-get update && sudo apt-get install -y $(DEPS_APT)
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
ifeq ($(OS),Windows_NT)
	cmake -E copy $(BUILD_DIR)/Server/$(SNAME) .
	cmd /c "copy /Y build\*.dll ."
endif

run:
	./$(BUILD_DIR)/$(NAME)

serv:
	./$(BUILD_DIR)/Server/$(SNAME)

style:
	@echo "Applying coding style..."
	@$(STYLE_CMD)
	@echo "Style applied."

check-style:
	@echo "Checking coding style..."
	@$(CHECK_CMD)
	@echo "Style check passed."

clean:
	cmake -E remove_directory $(BUILD_DIR)

fclean: clean
	cmake -E remove -f $(NAME)
	cmake -E remove -f $(NAME_RAW)_Server.exe
	cmake -E remove -f $(NAME_RAW)_Server
	cmake -E remove -f libRTypeECS.a
	cmake -E remove -f libRTypeNetworkLib.a
	cmake -E remove -f libRTypeNetworkLib.dll
	cmake -E remove -f nul
ifeq ($(OS),Windows_NT)
	-cmd /c "del /Q *.dll 2>nul"
endif

re: fclean all

.PHONY: all config build run serv style check-style clean fclean re deps