set(SERVER_SOURCES
    main.cpp
    LobbyManager.cpp
    Game/WaveManager.cpp
    Systems/Sys_Bounds.cpp
    Systems/Sys_EnemyAI.cpp
    Systems/Sys_ServerCollision.cpp
    Systems/Sys_ServerLifetime.cpp
)

add_executable(R-Type_Server ${SERVER_SOURCES})

target_include_directories(R-Type_Server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(R-Type_Server PRIVATE
    RTypeECS
    RTypeNetworkLib
    ProtocolLib
    InterfaceLib
    asio::asio
    SFML::System
    SFML::Network
)

add_custom_command(TARGET R-Type_Server POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:R-Type_Server>
    ${CMAKE_SOURCE_DIR}/R-Type_Server
    COMMENT "Copying Server Executable to Root"
)