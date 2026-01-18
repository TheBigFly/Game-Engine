cmake_minimum_required(VERSION 3.16)

set(BOMBERMAN_CLIENT_SOURCES
    Client.cpp
    MainMenuScene.cpp
    WaitingRoomScene.cpp
    LobbyListScene.cpp
    InputManager.cpp
    LobbyClient.cpp
    SceneManager.cpp
    EntityFactory.cpp
    ChangeNameScene.cpp
    BombermanGameClient.cpp
    BombermanGameScene.cpp
    GameResultScene.cpp
    Generate_Drawable.cpp
    SettingsScene.cpp
)

add_library(BombermanClientLib STATIC ${BOMBERMAN_CLIENT_SOURCES})

target_include_directories(BombermanClientLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(BombermanClientLib PUBLIC
    RTypeECS
    InterfaceLib
    RTypeLib
)
