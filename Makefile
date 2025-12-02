NAME_RAW    = RType
BUILD_DIR   = build
VCPKG_CHAIN = vcpkg/scripts/buildsystems/vcpkg.cmake

ifeq ($(OS),Windows_NT)
    NAME     = $(NAME_RAW).exe
    GEN      = "MinGW Makefiles"
    TRIPLET  = x64-mingw-dynamic
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic
    DEPS_CMD = echo "On Windows, please ensure MinGW and CMake are installed manually."
else
    NAME     = $(NAME_RAW)
    GEN      = "Unix Makefiles"
    TRIPLET  = x64-linux
    HOST_TRIPLET = -DVCPKG_HOST_TRIPLET=x64-linux
    DEPS_CMD = sudo apt-get update && sudo apt-get install -y $(LINUX_DEPS)
endif

all: config build

deps:
	@echo "Checking/Installing System Dependencies..."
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

clean:
	cmake -E remove_directory $(BUILD_DIR)

fclean: clean
	cmake -E remove -f $(NAME)

re: fclean all

.PHONY: all config build run clean fclean re deps