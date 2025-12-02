NAME        = RType.exe

BUILD_DIR = build
VCPKG_CHAIN = vcpkg/scripts/buildsystems/vcpkg.cmake

all: config build

config:
	cmake -S . -B $(BUILD_DIR) -G "MinGW Makefiles" \
		-DCMAKE_TOOLCHAIN_FILE=$(VCPKG_CHAIN) \
		-DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic \
		-DVCPKG_HOST_TRIPLET=x64-mingw-dynamic

build:
	cmake --build $(BUILD_DIR)

run:
	./$(BUILD_DIR)/$(NAME)

clean:
	cmake -E remove_directory $(BUILD_DIR)

fclean: clean

re: fclean all

.PHONY: all config build clean fclean re