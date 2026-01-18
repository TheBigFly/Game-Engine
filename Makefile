BUILD_DIR   = build
TEST_DIR    = build_tests
VCPKG_CHAIN = vcpkg/scripts/buildsystems/vcpkg.cmake

# Executable names
RTYPE_CLIENT = r-type_client
RTYPE_SERVER = r-type_server
BOMB_CLIENT  = bomb_client
BOMB_SERVER  = bomb_server

DEPS_APT    = build-essential cmake git curl zip unzip tar pkg-config \
              libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
              libgl1-mesa-dev libfreetype6-dev libopenal-dev libflac-dev libvorbis-dev

DEPS_DNF    = gcc-c++ make cmake git curl zip unzip tar pkgconf-pkg-config \
              libX11-devel libXrandr-devel libXcursor-devel libXi-devel \
              systemd-devel mesa-libGL-devel freetype-devel \
              openal-soft-devel flac-devel libvorbis-devel

ifeq ($(OS),Windows_NT)
    GEN          = "MinGW Makefiles"
    TRIPLET      = x64-mingw-dynamic
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic
    DEPS_CMD     = echo "On Windows, please ensure MinGW and CMake are installed manually."
    CHECK_CMD    = echo "Style check skipped on Windows"
    CLANG_BIN    = clang-format
    STYLE_CMD    = powershell -Command "Get-ChildItem -Recurse -Include *.cpp,*.hpp,*.h,*.c | Where-Object { $$_.FullName -notmatch 'build' -and $$_.FullName -notmatch 'vcpkg' -and $$_.FullName -notmatch '.git' } | ForEach-Object { clang-format -i -style=file $$_.FullName }"
    CHECK_CMD    = powershell -Command "Get-ChildItem -Recurse -Include *.cpp,*.hpp,*.h,*.c | Where-Object { $$_.FullName -notmatch 'build' -and $$_.FullName -notmatch 'vcpkg' -and $$_.FullName -notmatch '.git' } | ForEach-Object { clang-format --dry-run --Werror -style=file $$_.FullName }"
else
    CLANG_BIN = clang-format
    UNAME_S := $(shell uname -s)
    STYLE_EXT    = \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" -o -name "*.c" \)
    STYLE_IGNORE = -not -path "./build/*" -not -path "./vcpkg/*" -not -path "./.git/*" -not -path "./.cache/*"    
    STYLE_CMD    = find . -type f $(STYLE_EXT) $(STYLE_IGNORE) | xargs $(CLANG_BIN) -i -style=file
    CHECK_CMD    = find . -type f $(STYLE_EXT) $(STYLE_IGNORE) | xargs $(CLANG_BIN) --dry-run --Werror -style=file
    GEN          = "Unix Makefiles"

    ifeq ($(UNAME_S),Darwin)
        # macOS support
        UNAME_M := $(shell uname -m)
        ifeq ($(UNAME_M),arm64)
            TRIPLET      = arm64-osx
            HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=arm64-osx
        else
            TRIPLET      = x64-osx
            HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-osx
        endif
        DEPS_CMD = brew install cmake pkg-config
    else
        # Linux support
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

all: config build install_gcovr build_tests

deps:
	@echo "Installing System Dependencies..."
	$(DEPS_CMD)

config:
	@echo "Configuration RELEASE..."
	cmake -S . -B $(BUILD_DIR) -G $(GEN) \
		-DCMAKE_TOOLCHAIN_FILE=$(VCPKG_CHAIN) \
		-DVCPKG_TARGET_TRIPLET=$(TRIPLET) \
		$(HOST_TRIPLET) \
		-DCMAKE_BUILD_TYPE=Release \
		-DENABLE_COVERAGE=OFF

build:
	@echo "Compilation du JEU..."
	cmake --build $(BUILD_DIR) --parallel
ifeq ($(OS),Windows_NT)
	cmd /c "copy /Y build\R-type\*.dll . >nul 2>&1 || echo DLLs already present"
endif

rtype_run:
	./$(RTYPE_CLIENT)

rtype_server:
	./$(RTYPE_SERVER)

bomb_run:
	./$(BOMB_CLIENT)

bomb_server:
	./$(BOMB_SERVER)

config_tests:
	@echo "Configuration TESTS..."
	cmake -S . -B $(TEST_DIR) -G $(GEN) \
		-DCMAKE_TOOLCHAIN_FILE=$(VCPKG_CHAIN) \
		-DVCPKG_TARGET_TRIPLET=$(TRIPLET) \
		$(HOST_TRIPLET) \
		-DCMAKE_BUILD_TYPE=Debug \
		-DENABLE_COVERAGE=ON

build_tests:
	@echo "Compilation des TESTS..."
	cmake --build $(TEST_DIR) --parallel

install_gcovr: config_tests
	cmake --build $(TEST_DIR) --target install_gcovr

tests_run: config_tests build_tests
	@echo "Lancement des tests..."
	cd $(TEST_DIR) && ctest --output-on-failure

coverage: tests_run
	cmake --build $(TEST_DIR) --target coverage
	@echo "Generated coverage report: $(TEST_DIR)/coverage.html"

style:
	@echo "Applying coding style..."
	@$(STYLE_CMD)

check-style:
	@echo "Checking coding style..."
	@$(CHECK_CMD)

clean:
	cmake -E remove_directory $(BUILD_DIR)
	cmake -E remove_directory $(TEST_DIR)

fclean: clean
	cmake -E remove -f $(RTYPE_CLIENT) $(RTYPE_CLIENT).exe
	cmake -E remove -f $(RTYPE_SERVER) $(RTYPE_SERVER).exe
	cmake -E remove -f $(BOMB_CLIENT) $(BOMB_CLIENT).exe
	cmake -E remove -f $(BOMB_SERVER) $(BOMB_SERVER).exe
	cmake -E remove -f coverage.html
ifeq ($(OS),Windows_NT)
	-cmd /c "del /Q *.dll *.a 2>nul"
endif

re: fclean config build

.PHONY: all deps config build rtype_run rtype_server bomb_run bomb_server config_tests build_tests tests_run coverage install_gcovr style check-style clean fclean re