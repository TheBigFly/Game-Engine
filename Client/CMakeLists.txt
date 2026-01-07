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

add_subdirectory(Graphical)

add_library(ClientLib STATIC ${CLIENT_SOURCES})

target_include_directories(ClientLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ClientLib PUBLIC 
    GraphicalLib
    RTypeECS
    InterfaceLib
    RTypeNetworkLib
)