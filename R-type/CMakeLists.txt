cmake_minimum_required(VERSION 3.18)

add_subdirectory(Client)
add_subdirectory(Server)

set(CLIENT_EXE_SOURCES
    Client/Main.cpp
    ../Lib/Network/Asio/AsioNetworkFactory.cpp
)

add_executable(r-type_client ${CLIENT_EXE_SOURCES})

target_include_directories(r-type_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Client
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(r-type_client PRIVATE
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
    add_custom_command(TARGET r-type_client POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:r-type_client>
        ${CMAKE_SOURCE_DIR}/r-type_client.exe
        COMMENT "Copying r-type_client Client to Root (Windows)"
    )
else()
    add_custom_command(TARGET r-type_client POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:r-type_client>
        ${CMAKE_SOURCE_DIR}/r-type_client
        COMMENT "Copying r-type_client Client to Root (Unix)"
    )
endif()

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")
    
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:r-type_client>
            COMMENT "Copie DLL Main to Build Dir: ${DLL}"
        )
        add_custom_command(TARGET r-type_client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" ${CMAKE_SOURCE_DIR}
            COMMENT "Copie DLL Main to Root: ${DLL}"
        )
    endforeach()
endif()