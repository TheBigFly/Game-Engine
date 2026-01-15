cmake_minimum_required(VERSION 3.18)

project(R-Type VERSION 1.0 LANGUAGES CXX)

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0601)
    add_compile_definitions(WIN32_LEAN_AND_MEAN)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

option(ENABLE_COVERAGE "Active le code coverage (Debug mode recommandé)" OFF)

if(ENABLE_COVERAGE)
    if ("${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang" OR "${CMAKE_CXX_COMPILER_ID}" MATCHES "GNU")
        add_compile_options(--coverage)
        add_link_options(--coverage)
        message(STATUS "Code Coverage ACTIVE")
    else()
        message(WARNING "Coverage non supporté par ce compilateur (besoin de GCC ou Clang)")
    endif()
endif()

find_package(asio CONFIG REQUIRED)
find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Server)
add_subdirectory(Client)
add_subdirectory(Lib)

set(SOURCES Client/Main.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE
    RTypeECS SFML::Graphics SFML::Window SFML::System SFML::Audio SFML::Network
    InterfaceLib ProtocolLib RTypeNetworkLib ClientLib asio::asio RTypeLib
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie DLL Main: ${DLL}"
        )
    endforeach()
endif()

if(UNIX)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/lib")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/lib")
    file(GLOB LIBS_REL "${DIR_RELEASE}/*.so*" "${DIR_RELEASE}/*.dylib")
    file(GLOB LIBS_DBG "${DIR_DEBUG}/*.so*"   "${DIR_DEBUG}/*.dylib")
    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB}" $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie Lib Unix Main: ${LIB}"
        )
    endforeach()
endif()

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(r-type_tests 
    tests/UnitTests.cpp
    tests/Ecs/UnitTests_Registry.cpp 
    tests/Ecs/UnitTests_SparseArray.cpp
    tests/Ecs/UnitTests_GameLogic.cpp
    tests/Ecs/UnitTests_SystemManager.cpp
    tests/Ecs/UnitTests_Input.cpp
    tests/Client/UnitTests_EntityFactory.cpp
    tests/Client/UnitTests_SceneManager.cpp
    tests/Client/UnitTests_InputManager.cpp
    tests/Client/UnitTests_GenerateDrawable.cpp
    tests/Client/UnitTests_LobbyClient.cpp
    tests/Client/UnitTests_MainMenu.cpp
    tests/Client/UnitTests_ChangeNameScene.cpp
    tests/Client/UnitTests_CreateLobbyScene.cpp
    tests/Client/UnitTests_LobbyListScene.cpp
    tests/Client/UnitTests_GameResultScene.cpp
    tests/Client/UnitTests_WaitingRoomScene.cpp
    tests/Client/UnitTests_GameClient.cpp
    tests/Client/UnitTests_GameScene.cpp
    tests/Server/UnitTests_Sys_Bounds.cpp
    tests/Server/UnitTests_Sys_DamageProcessing.cpp
    tests/Server/UnitTests_Sys_GameRules.cpp
    tests/Server/UnitTests_Sys_CleanupProcessing.cpp
    tests/Server/UnitTests_Sys_Shooting.cpp

    Lib/Ecs/Systems/Sys_Movement.cpp
    Lib/Ecs/Systems/Sys_Collision.cpp
    Lib/Ecs/Systems/Sys_Death.cpp
    Lib/Ecs/Systems/Sys_Destruction.cpp
    Lib/Ecs/Systems/Manager/System_Manager.cpp
    Lib/Ecs/Systems/Sys_Input.cpp
    Client/EntityFactory.cpp
    Client/SceneManager.cpp
    Client/Generate_Drawable.cpp
    Client/InputManager.cpp
    Client/MainMenuScene.cpp
    Client/LobbyClient.cpp
    Client/ChangeNameScene.cpp
    Client/CreateLobbyScene.cpp
    Client/LobbyListScene.cpp
    Client/GameResultScene.cpp
    Client/WaitingRoomScene.cpp
    Client/GameClient.cpp
    Client/GameScene.cpp
    Server/Systems/Sys_Bounds.cpp
    Server/Systems/Sys_DamageProcessing.cpp
    Server/Systems/Sys_GameRules.cpp
    Server/Systems/Sys_CleanupProcessing.cpp
    Server/Systems/Sys_Shooting.cpp
    Server/Systems/Sys_ServerLifetime.cpp
    Server/Systems/Sys_ServerCollision.cpp
)

target_link_libraries(r-type_tests PRIVATE
    GTest::gtest_main GTest::gmock
    RTypeECS ProtocolLib RTypeNetworkLib RTypeLib asio::asio SFML::System SFML::Network
)

if(WIN32)
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie DLL Tests: ${DLL}"
        )
    endforeach()
    if(MINGW)
        target_link_options(r-type_tests PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lstdc++ -lpthread -Wl,-Bdynamic)
    endif()
    set(INTERNAL_LIBS 
        RTypeNetworkLib 
        RTypeECS 
        ProtocolLib
    )
    foreach(TARGET_LIB ${INTERNAL_LIBS})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:${TARGET_LIB}>      
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie de la lib interne : ${TARGET_LIB}"
        )
    endforeach()
endif()

if(UNIX)
    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB}" $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie Lib Unix Tests: ${LIB}"
        )
    endforeach()
endif()

include(GoogleTest)

get_filename_component(COMPILER_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)

if(WIN32)
    file(TO_NATIVE_PATH "${COMPILER_DIR}" NATIVE_COMPILER_DIR)
    file(TO_NATIVE_PATH "${CMAKE_CURRENT_BINARY_DIR}" NATIVE_BUILD_DIR)

    gtest_discover_tests(r-type_tests
        DISCOVERY_MODE PRE_TEST
        PROPERTIES ENVIRONMENT "PATH=${NATIVE_COMPILER_DIR};${NATIVE_BUILD_DIR};$ENV{PATH}"
    )
else()
    gtest_discover_tests(r-type_tests DISCOVERY_MODE PRE_TEST)
endif()

if(ENABLE_COVERAGE)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    
    add_custom_target(install_gcovr
        COMMAND ${Python3_EXECUTABLE} -m pip install gcovr
        COMMENT "Installation de gcovr..."
    )

add_custom_target(coverage
        COMMAND ${Python3_EXECUTABLE} -m gcovr 
            -r ${CMAKE_SOURCE_DIR} 
            --html-details -o coverage.html 
            
            -e "tests/"
            -e "build/"
            -e "build_tests/"
            -e ".git/"
            
            -e ".*vcpkg.*"
            -e ".*_deps.*"
            -e ".*CompilerId.*"
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Generation du rapport coverage.html..."
    )
endif()