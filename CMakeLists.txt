cmake_minimum_required(VERSION 3.14)

project(R-Type VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

find_package(asio CONFIG REQUIRED)

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Ecs)
add_subdirectory(Server)
add_subdirectory(Network)
add_subdirectory(Client)

set(SOURCES Client/Main.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE
    RTypeECS
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
    SFML::Network
    InterfaceLib
    ProtocolLib
    RTypeNetworkLib
    ClientLib
    asio::asio
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")

    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")

    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie de la dÃ©pendance : ${DLL}"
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
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIB}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copying Unix Shared Lib: ${LIB}"
        )
    endforeach()
endif()

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(r-type_tests tests/UnitTests.cpp
    tests/UnitTests_Registry.cpp 
    tests/UnitTests_SparseArray.cpp
    tests/UnitTests_GameLogic.cpp
    tests/UnitTests_SystemManager.cpp
    Ecs/Systems/Sys_Movement.cpp
    Ecs/Systems/Sys_Collision.cpp
    Ecs/Systems/Sys_Death.cpp
    Ecs/Systems/Sys_Destruction.cpp
    Ecs/Systems/Manager/System_Manager.cpp
    )

target_link_libraries(r-type_tests PRIVATE
    GTest::gtest_main
    GTest::gmock
    
    RTypeECS
    ProtocolLib
    RTypeNetworkLib
    asio::asio
    SFML::System
    SFML::Network
)

include(GoogleTest)
gtest_discover_tests(r-type_tests)


if(WIN32)
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie DLL pour Tests: ${DLL}"
        )
    endforeach()
endif()

if(UNIX)
    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIB}"
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie Lib Unix pour Tests: ${LIB}"
        )
    endforeach()
endif()