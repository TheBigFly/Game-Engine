cmake_minimum_required(VERSION 3.18)

project(Bomberman VERSION 1.0 LANGUAGES CXX)

# Include Client subdirectory
add_subdirectory(Client)

set(SERVER_SOURCES
    Server/BombermanMain.cpp
    Server/LobbyManager.cpp
    Server/BombermanGame.cpp
    Server/Systems/Sys_BombUpdate.cpp
    Server/Systems/Sys_ExplosionProcessing.cpp
    Server/Systems/Sys_GameRules.cpp
    Server/Systems/Sys_PlayerMovement.cpp
    Server/Systems/Sys_PowerupCollection.cpp
)

add_executable(Bomberman_server ${SERVER_SOURCES})

target_include_directories(Bomberman_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Server
    ${CMAKE_SOURCE_DIR}
)

find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(Bomberman_server PRIVATE
    RTypeECS
    RTypeNetworkLib
    ProtocolLib
    InterfaceLib
    asio::asio
    SFML::System
    SFML::Network
    nlohmann_json::nlohmann_json
)

if(WIN32)
    add_custom_command(TARGET Bomberman_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Bomberman_server>
        ${CMAKE_SOURCE_DIR}/Bomberman_server.exe
        COMMENT "Copying Bomberman Server to Root (Windows)"
    )
else()
    add_custom_command(TARGET Bomberman_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Bomberman_server>
        ${CMAKE_SOURCE_DIR}/Bomberman_server
        COMMENT "Copying Bomberman Server to Root (Unix)"
    )
endif()