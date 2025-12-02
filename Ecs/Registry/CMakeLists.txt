file(GLOB_RECURSE SYS_HEADERS "*.hpp")
file(GLOB_RECURSE SYS_HEADERS "*.cpp")

add_library(RegistryLib INTERFACE)

target_include_directories(RegistryLib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}
)