cmake_minimum_required(VERSION 3.16)

set(BOMBERMAN_CLIENT_SOURCES
    Main.cpp
    Client.cpp
    MainMenuScene.cpp
    WaitingRoomScene.cpp
    LobbyListScene.cpp
    BombermanGameClient.cpp
    BombermanGameScene.cpp
    GameResultScene.cpp
    Generate_Drawable.cpp
)

add_executable(Bomberman_Client ${BOMBERMAN_CLIENT_SOURCES})

# Place executable at project root (not build folder)
set_target_properties(Bomberman_Client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

target_include_directories(Bomberman_Client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(Bomberman_Client PRIVATE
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
    RTypeLib
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET Bomberman_Client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:Bomberman_Client>
            COMMENT "Copie DLL Bomberman: ${DLL}"
        )
    endforeach()
endif()

if(UNIX)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/lib")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/lib")
    file(GLOB LIBS_REL "${DIR_RELEASE}/*.so*" "${DIR_RELEASE}/*.dylib")
    file(GLOB LIBS_DBG "${DIR_DEBUG}/*.so*"   "${DIR_DEBUG}/*.dylib")
    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET Bomberman_Client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB}" $<TARGET_FILE_DIR:Bomberman_Client>
            COMMENT "Copie Lib Unix Bomberman: ${LIB}"
        )
    endforeach()
endif()
