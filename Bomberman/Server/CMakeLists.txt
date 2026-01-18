set(SERVER_SOURCES
    BombermanMain.cpp
    LobbyManager.cpp
    BombermanGame.cpp
    Systems/Sys_BombUpdate.cpp
    Systems/Sys_ExplosionProcessing.cpp
    Systems/Sys_GameRules.cpp
    Systems/Sys_PlayerMovement.cpp
    Systems/Sys_PowerupCollection.cpp
)

add_executable(bomb_server ${SERVER_SOURCES})

target_include_directories(bomb_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/Lib
)

find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(bomb_server PRIVATE
    RTypeECS
    RTypeLib
    ProtocolLib
    InterfaceLib
    asio::asio
    SFML::System
    SFML::Network
    nlohmann_json::nlohmann_json
)

if(WIN32)
    set(SERVER_OUTPUT_NAME "bomb_server.exe")

    add_custom_command(TARGET bomb_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:bomb_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Bomberman Server to Root (Windows)"
    )
    add_custom_command(TARGET bomb_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeNetworkLib>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeNetworkLib DLL to Root"
    )
    add_custom_command(TARGET bomb_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeECS>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeECS DLL to Root"
    )
elseif(UNIX)
    set(SERVER_OUTPUT_NAME "bomb_server")

    add_custom_command(TARGET bomb_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:bomb_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Bomberman Server to Root (Linux/Unix)"
    )
else()
    set(SERVER_OUTPUT_NAME "bomb_server")

    add_custom_command(TARGET bomb_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:bomb_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Bomberman Server to Root (Other OS)"
    )
endif()
