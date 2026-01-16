cmake_minimum_required(VERSION 3.16)

set(LIB_SOURCES
    Graphical/DrawableTextures.cpp
    Graphical/GraphicalLibrary.cpp
    GameSettings.cpp
)

add_subdirectory(Ecs)
add_subdirectory(Graphical)
add_subdirectory(Network)

add_library(RTypeLib STATIC ${LIB_SOURCES})

target_include_directories(RTypeLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(RTypeLib PUBLIC 
    GraphicalLib
    RTypeNetworkLib
)