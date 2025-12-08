cmake_minimum_required(VERSION 3.16)

file(GLOB_RECURSE SRC_FILES "*.cpp")

add_library(ProtocolLib STATIC ${SRC_FILES})

target_include_directories(ProtocolLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)
