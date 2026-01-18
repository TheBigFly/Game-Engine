set(SERVER_SOURCES
    main.cpp
    LobbyManager.cpp
    RTypeServer.cpp
    Game/WaveManager.cpp
    Game/LevelLoader.cpp
    Game/Behaviors/LinearBehavior.cpp
    Game/Behaviors/ZigzagBehavior.cpp
    Game/Behaviors/ShooterBehavior.cpp
    Game/Behaviors/BossBehavior.cpp
    Game/Behaviors/FinalBossBehavior.cpp
    Game/Behaviors/PodBehavior.cpp
    Game/Behaviors/BehaviorRegistry.cpp
    Systems/Sys_Bounds.cpp
    Systems/Sys_CleanupProcessing.cpp
    Systems/Sys_DamageProcessing.cpp
    Systems/Sys_EnemyAI.cpp
    Systems/Sys_GameRules.cpp
    Systems/Sys_InputProcessing.cpp
    Systems/Sys_NetworkSync.cpp
    Systems/Sys_ServerCollision.cpp
    Systems/Sys_ServerLifetime.cpp
    Systems/Sys_Shooting.cpp
    Systems/Sys_WaveSpawner.cpp
)

add_executable(r-type_server ${SERVER_SOURCES})

target_include_directories(r-type_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(r-type_server PRIVATE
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
    set(SERVER_OUTPUT_NAME "r-type_server.exe")

    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:r-type_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Windows)"
    )
    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeNetworkLib>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeNetworkLib DLL to Root"
    )
    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:RTypeECS>
        ${CMAKE_SOURCE_DIR}
        COMMENT "Copying RTypeECS DLL to Root"
    )
elseif(UNIX)
    set(SERVER_OUTPUT_NAME "r-type_server")
    
    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:r-type_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Linux/Unix)"
    )
else()
    set(SERVER_OUTPUT_NAME "r-type_server")

    add_custom_command(TARGET r-type_server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:r-type_server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Other OS)"
    )
endif()