cmake_minimum_required(VERSION 3.16)

set(CLIENT_SOURCES
    Client.cpp
    GameClient.cpp
    LobbyClient.cpp
    InputManager.cpp
    EntityFactory.cpp
    SceneManager.cpp
    GameScene.cpp
    GameResultScene.cpp
    MainMenuScene.cpp
    CreateLobbyScene.cpp
    ChangeNameScene.cpp
    LobbyListScene.cpp
    WaitingRoomScene.cpp
    Generate_Drawable.cpp
)

add_subdirectory(Lib/Graphical)
add_subdirectory(Lib/Network)

add_library(RTypeLib STATIC ${CLIENT_SOURCES})

target_include_directories(RTypeLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(RTypeLib PUBLIC 
    GraphicalLib
    NetworkLib
)