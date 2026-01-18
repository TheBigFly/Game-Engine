cmake_minimum_required(VERSION 3.16)

file(GLOB_RECURSE GRAPHICAL_SOURCES "*.cpp")

add_library(GraphicalLib STATIC ${GRAPHICAL_SOURCES})

target_include_directories(GraphicalLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(GraphicalLib PUBLIC 
    SFML::Graphics 
    SFML::Window 
    SFML::Audio 
    SFML::System 
)