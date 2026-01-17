cmake_minimum_required(VERSION 3.18)

add_subdirectory(Client)
add_subdirectory(Server)

set(CLIENT_EXE_SOURCES
    Client/Main.cpp
)

add_executable(R-Type ${CLIENT_EXE_SOURCES})

target_include_directories(R-Type PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Client
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(R-Type PRIVATE
    ClientLib
    RTypeECS
    RTypeNetworkLib
    ProtocolLib
    InterfaceLib
    RTypeLib
    asio::asio
    SFML::Graphics SFML::Window SFML::System SFML::Audio SFML::Network
)

if(WIN32)
    add_custom_command(TARGET R-Type POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type>
        ${CMAKE_SOURCE_DIR}/R-Type.exe
        COMMENT "Copying R-Type Client to Root (Windows)"
    )
else()
    add_custom_command(TARGET R-Type POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type>
        ${CMAKE_SOURCE_DIR}/R-Type
        COMMENT "Copying R-Type Client to Root (Unix)"
    )
endif()