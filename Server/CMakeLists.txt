set(SERVER_LIB_SOURCES
    LobbyManager.cpp
    RTypeServer.cpp
    Game/WaveManager.cpp
    Systems/Sys_Bounds.cpp
    Systems/Sys_EnemyAI.cpp
    Systems/Sys_ServerCollision.cpp
    Systems/Sys_ServerLifetime.cpp
)

add_library(ServerLib STATIC ${SERVER_LIB_SOURCES})

target_include_directories(ServerLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(ServerLib PUBLIC
    RTypeECS
    ProtocolLib
    InterfaceLib
    asio::asio
    SFML::System
    SFML::Network
)

set(SERVER_SOURCES
    main.cpp
)

add_executable(R-Type_Server ${SERVER_SOURCES})

target_include_directories(R-Type_Server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(R-Type_Server PRIVATE
    ServerLib
    RTypeECS
    RTypeNetworkLib
    ProtocolLib
    InterfaceLib
    asio::asio
    SFML::System
    SFML::Network
)

if(WIN32)
    set(SERVER_OUTPUT_NAME "R-Type_Server.exe")

    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Windows)"
    )
    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeNetworkLib>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeNetworkLib DLL to Root"
    )
    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeECS>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeECS DLL to Root"
    )
elseif(UNIX)
    set(SERVER_OUTPUT_NAME "R-Type_Server")
    
    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Linux/Unix)"
    )
else()
    set(SERVER_OUTPUT_NAME "R-Type_Server")

    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Other OS)"
    )
endif()