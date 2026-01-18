cmake_minimum_required(VERSION 3.18)

add_executable(r-type_tests
    Ecs/UnitTests_Registry.cpp 
    Ecs/UnitTests_SparseArray.cpp
    Ecs/UnitTests_GameLogic.cpp
    Ecs/UnitTests_SystemManager.cpp
    Ecs/UnitTests_Input.cpp
    Ecs/UnitTests_Sys_ButtonInteraction.cpp
    Ecs/UnitTests_Sys_Extrapolation.cpp
    Ecs/UnitTests_Components_Data.cpp
    Ecs/UnitTests_Sys_Rendering.cpp
    Ecs/UnitTests_Sys_Sound_Weapon.cpp
    Ecs/UnitTests_Sys_Scrolling.cpp
    Ecs/UnitTests_Sys_PlayerEvents.cpp
    Ecs/UnitTests_Sys_Render_Network.cpp

    Network/UnitTests_Packet.cpp
    Network/UnitTests_PacketBuilder.cpp
    Network/UnitTests_LobbyTypes.cpp
    Network/UnitTests_AsioClient.cpp
    Network/UnitTests_AsioNetworkFactory.cpp
    Network/UnitTests_AsioServer.cpp
    Network/UnitTests_AsioTcpClient.cpp
    Network/UnitTests_AsioTcpServer.cpp

    Client/UnitTests_EntityFactory.cpp
    Client/UnitTests_SceneManager.cpp
    Client/UnitTests_InputManager.cpp
    Client/UnitTests_GenerateDrawable.cpp
    Client/UnitTests_LobbyClient.cpp
    Client/UnitTests_MainMenu.cpp
    Client/UnitTests_ChangeNameScene.cpp
    Client/UnitTests_CreateLobbyScene.cpp
    Client/UnitTests_LobbyListScene.cpp
    Client/UnitTests_GameResultScene.cpp
    Client/UnitTests_WaitingRoomScene.cpp
    Client/UnitTests_GameClient.cpp
    Client/UnitTests_GameScene.cpp
    Client/UnitTests_GameSettings.cpp

    Server/UnitTests_Sys_Bounds.cpp
    Server/UnitTests_Sys_CleanupProcessing.cpp
    Server/UnitTests_Sys_DamageProcessing.cpp
    Server/UnitTests_Sys_GameRules.cpp
    Server/UnitTests_Sys_InputProcessing.cpp
    Server/UnitTests_Sys_ServerCollision.cpp
    Server/UnitTests_Sys_Shooting.cpp
    Server/UnitTests_Sys_ServerLifetime.cpp
    Server/UnitTests_Sys_WaveSpawner.cpp
    Server/UnitTests_Sys_EnemyAI.cpp
    Server/UnitTests_Sys_NetworkSync.cpp
    Server/UnitTests_WaveManager.cpp
    Server/UnitTests_LevelLoader.cpp
    Server/UnitTests_Behaviors.cpp

    Graphical/UnitTests_DrawableTextures.cpp
    Graphical/UnitTests_GraphicalLibrary.cpp

    ../Lib/Ecs/Systems/Sys_ButtonInteraction.cpp
    ../Lib/Ecs/Systems/Sys_Extrapolation.cpp
    ../Lib/Ecs/Systems/Sys_Movement.cpp
    ../Lib/Ecs/Systems/Sys_Collision.cpp
    ../Lib/Ecs/Systems/Sys_Death.cpp
    ../Lib/Ecs/Systems/Sys_Destruction.cpp
    ../Lib/Ecs/Systems/Manager/System_Manager.cpp
    ../Lib/Ecs/Systems/Sys_Input.cpp
    ../Lib/Ecs/Systems/Sys_DrawBackground.cpp
    ../Lib/Ecs/Systems/Sys_DrawSprite.cpp
    ../Lib/Ecs/Systems/Sys_DrawText.cpp
    ../Lib/Ecs/Systems/Sys_Sound.cpp
    ../Lib/Ecs/Systems/Sys_Weapon.cpp
    ../Lib/Ecs/Systems/Sys_Scrolling.cpp
    ../Lib/Ecs/Systems/Sys_Render.cpp
    ../Lib/Ecs/Systems/Sys_Network.cpp
    ../Lib/Ecs/Systems/Sys_PlayerEvents.cpp

    ../Lib/Network/Protocol/Packet.cpp
    ../Lib/Network/Asio/AsioClient.cpp
    ../Lib/Network/Asio/AsioNetworkFactory.cpp
    ../Lib/Network/Asio/AsioClient.cpp
    ../Lib/Network/Asio/AsioServer.cpp
    ../Lib/Network/Asio/AsioTcpClient.cpp
    ../Lib/Network/Asio/AsioTcpServer.cpp

    ../Lib/Graphical/DrawableTextures.cpp
    ../Lib/Graphical/GraphicalLibrary.cpp
    ../Lib/Graphical/GameSettings.cpp

    ../R-type/Client/EntityFactory.cpp
    ../R-type/Client/SceneManager.cpp
    ../R-type/Client/Generate_Drawable.cpp
    ../R-type/Client/InputManager.cpp
    ../R-type/Client/MainMenuScene.cpp
    ../R-type/Client/LobbyClient.cpp
    ../R-type/Client/ChangeNameScene.cpp
    ../R-type/Client/CreateLobbyScene.cpp
    ../R-type/Client/LobbyListScene.cpp
    ../R-type/Client/GameResultScene.cpp
    ../R-type/Client/WaitingRoomScene.cpp
    ../R-type/Client/GameClient.cpp
    ../R-type/Client/GameScene.cpp
    ../R-type/Client/SettingsScene.cpp

    ../R-type/Server/Systems/Sys_Bounds.cpp
    ../R-type/Server/Systems/Sys_CleanupProcessing.cpp
    ../R-type/Server/Systems/Sys_DamageProcessing.cpp
    ../R-type/Server/Systems/Sys_GameRules.cpp
    ../R-type/Server/Systems/Sys_InputProcessing.cpp
    ../R-type/Server/Systems/Sys_ServerCollision.cpp
    ../R-type/Server/Systems/Sys_Shooting.cpp
    ../R-type/Server/Systems/Sys_ServerLifetime.cpp
    ../R-type/Server/Systems/Sys_WaveSpawner.cpp
    ../R-type/Server/Systems/Sys_EnemyAI.cpp
    ../R-type/Server/Systems/Sys_NetworkSync.cpp

    ../R-type/Server/Game/WaveManager.cpp
    ../R-type/Server/Game/LevelLoader.cpp
    ../R-type/Server/Game/Behaviors/BehaviorRegistry.cpp
    ../R-type/Server/Game/Behaviors/LinearBehavior.cpp
    ../R-type/Server/Game/Behaviors/ZigzagBehavior.cpp
    ../R-type/Server/Game/Behaviors/ShooterBehavior.cpp
    ../R-type/Server/Game/Behaviors/BossBehavior.cpp
    ../R-type/Server/Game/Behaviors/FinalBossBehavior.cpp
    ../R-type/Server/Game/Behaviors/PodBehavior.cpp
)

target_link_libraries(r-type_tests PRIVATE
    GTest::gtest_main 
    GTest::gmock
    RTypeECS 
    ProtocolLib 
    RTypeNetworkLib 
    RTypeLib 
    asio::asio 
    SFML::System 
    SFML::Network
)

if(WIN32)
    target_link_libraries(r-type_tests PRIVATE ws2_32)
endif()

target_include_directories(r-type_tests PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/R-type/Client
    ${CMAKE_SOURCE_DIR}/R-type/Server
    ${CMAKE_SOURCE_DIR}/Lib
)

include(GoogleTest)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")
    
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copying VCPKG DLL: ${DLL}"
        )
    endforeach()

    set(PROJECT_LIBS RTypeNetworkLib RTypeECS ProtocolLib)
    foreach(LIB_NAME ${PROJECT_LIBS})
        if(TARGET ${LIB_NAME}) 
            add_custom_command(TARGET r-type_tests POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${LIB_NAME}> $<TARGET_FILE_DIR:r-type_tests>
                COMMENT "Copying Project Lib ${LIB_NAME} to Tests"
            )
        endif()
    endforeach()

    gtest_discover_tests(r-type_tests DISCOVERY_MODE PRE_TEST)
else()
    if(UNIX)
        set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/lib")
        set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/lib")
        file(GLOB LIBS_REL "${DIR_RELEASE}/*.so*" "${DIR_RELEASE}/*.dylib")
        file(GLOB LIBS_DBG "${DIR_DEBUG}/*.so*"   "${DIR_DEBUG}/*.dylib")
        foreach(LIB ${LIBS_REL} ${LIBS_DBG})
            add_custom_command(TARGET r-type_tests POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB}" $<TARGET_FILE_DIR:r-type_tests>
                COMMENT "Copying Lib Unix Tests: ${LIB}"
            )
        endforeach()
    endif()
    
    gtest_discover_tests(r-type_tests)
endif()