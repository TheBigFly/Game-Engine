cmake_minimum_required(VERSION 3.16)

add_library(InterfaceLib INTERFACE)

target_include_directories(InterfaceLib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(InterfaceLib INTERFACE ProtocolLib)