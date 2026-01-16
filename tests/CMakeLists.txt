project(RTypeTests)

set(TEST_SOURCES
    UnitTests.cpp
    Ecs/UnitTests_Registry.cpp 
    Ecs/UnitTests_SparseArray.cpp
    Ecs/UnitTests_GameLogic.cpp
    Ecs/UnitTests_SystemManager.cpp
    Ecs/UnitTests_Input.cpp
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
    Server/UnitTests_Sys_Bounds.cpp
    Server/UnitTests_Sys_DamageProcessing.cpp
    Server/UnitTests_Sys_GameRules.cpp
    Server/UnitTests_Sys_CleanupProcessing.cpp
    Server/UnitTests_Sys_Shooting.cpp
    Server/UnitTests_Sys_ServerCollision.cpp
    Server/UnitTests_Sys_InputProcessing.cpp
    Server/UnitTests_Sys_ServerLifetime.cpp
    Server/UnitTests_Sys_NetworkSync.cpp
    Server/UnitTests_Sys_EnemyAI.cpp
    Server/UnitTests_Sys_WaveSpawner.cpp
    Server/UnitTests_Behaviors.cpp
    Server/UnitTests_LevelLoader.cpp
    Server/UnitTests_WaveManager.cpp
    Server/UnitTests_LobbyManager_Simple.cpp

    ../Lib/Ecs/Systems/Sys_Movement.cpp
    ../Lib/Ecs/Systems/Sys_Collision.cpp
    ../Lib/Ecs/Systems/Sys_Death.cpp
    ../Lib/Ecs/Systems/Sys_Destruction.cpp
    ../Lib/Ecs/Systems/Manager/System_Manager.cpp
    ../Lib/Ecs/Systems/Sys_Input.cpp
    ../Client/EntityFactory.cpp
    ../Client/SceneManager.cpp
    ../Client/Generate_Drawable.cpp
    ../Client/InputManager.cpp
    ../Client/MainMenuScene.cpp
    ../Client/LobbyClient.cpp
    ../Client/ChangeNameScene.cpp
    ../Client/CreateLobbyScene.cpp
    ../Client/LobbyListScene.cpp
    ../Client/GameResultScene.cpp
    ../Client/WaitingRoomScene.cpp
    ../Client/GameClient.cpp
    ../Client/GameScene.cpp
    ../Server/Systems/Sys_Bounds.cpp
    ../Server/Systems/Sys_DamageProcessing.cpp
    ../Server/Systems/Sys_GameRules.cpp
    ../Server/Systems/Sys_CleanupProcessing.cpp
    ../Server/Systems/Sys_Shooting.cpp
    ../Server/Systems/Sys_ServerLifetime.cpp
    ../Server/Systems/Sys_ServerCollision.cpp
    ../Server/Systems/Sys_InputProcessing.cpp
    ../Server/Systems/Sys_NetworkSync.cpp
    ../Server/Systems/Sys_EnemyAI.cpp
    ../Server/Systems/Sys_WaveSpawner.cpp  
    ../Server/Game/Behaviors/BehaviorRegistry.cpp
    ../Server/Game/Behaviors/LinearBehavior.cpp
    ../Server/Game/Behaviors/ZigzagBehavior.cpp
    ../Server/Game/Behaviors/ShooterBehavior.cpp
    ../Server/Game/Behaviors/BossBehavior.cpp
    ../Server/Game/WaveManager.cpp
    ../Server/LobbyManager.cpp
    ../Server/Game/LevelLoader.cpp
    ../Server/RTypeServer.cpp
)

add_executable(r-type_tests ${TEST_SOURCES})

target_include_directories(r-type_tests PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/Client
    ${CMAKE_SOURCE_DIR}/Server
    ${CMAKE_SOURCE_DIR}/Lib
)

target_link_libraries(r-type_tests PRIVATE
    GTest::gtest_main GTest::gmock
    RTypeECS ProtocolLib RTypeNetworkLib RTypeLib asio::asio SFML::System SFML::Network
)

set_target_properties(r-type_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")

    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie DLL Tests: ${DLL}"
        )
    endforeach()

    if(MINGW)
        target_link_options(r-type_tests PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lstdc++ -lpthread -Wl,-Bdynamic)
    endif()

    set(INTERNAL_LIBS RTypeNetworkLib RTypeECS ProtocolLib)
    foreach(TARGET_LIB ${INTERNAL_LIBS})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:${TARGET_LIB}>      
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie de la lib interne : ${TARGET_LIB}"
        )
    endforeach()
endif()

include(GoogleTest)
get_filename_component(COMPILER_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)

if(WIN32)
    file(TO_NATIVE_PATH "${COMPILER_DIR}" NATIVE_COMPILER_DIR)
    file(TO_NATIVE_PATH "${CMAKE_BINARY_DIR}" NATIVE_BUILD_DIR)

    gtest_discover_tests(r-type_tests
        DISCOVERY_MODE PRE_TEST
        PROPERTIES ENVIRONMENT "PATH=${NATIVE_COMPILER_DIR};${NATIVE_BUILD_DIR};$ENV{PATH}"
    )
else()
    gtest_discover_tests(r-type_tests DISCOVERY_MODE PRE_TEST)
endif()