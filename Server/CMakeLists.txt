# Define sources - This is platform-independent
set(SERVER_SOURCES
    main.cpp
    LobbyManager.cpp
    Game/WaveManager.cpp
    Systems/Sys_Bounds.cpp
    Systems/Sys_EnemyAI.cpp
    Systems/Sys_ServerCollision.cpp
    Systems/Sys_ServerLifetime.cpp
)

# Create the executable
add_executable(R-Type_Server ${SERVER_SOURCES})

# Include Directories (Platform-independent)
target_include_directories(R-Type_Server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

# Link Libraries (Platform-independent)
target_link_libraries(R-Type_Server PRIVATE
    RTypeECS
    RTypeNetworkLib
    ProtocolLib
    InterfaceLib
    # asio is usually the same, but you might need conditional logic here if using a system-specific version
    asio::asio
    SFML::System
    SFML::Network
)

# --- Platform-Specific Checks ---

# 1. WINDOWS Check
# CMake defines the WIN32 variable for Windows builds (including MinGW)
if(WIN32)
    # Define the final executable name for Windows (R-Type_Server.exe)
    set(SERVER_OUTPUT_NAME "R-Type_Server.exe")

    # The custom command to copy the executable (with .exe extension)
    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Windows)"
    )

# 2. LINUX/UNIX Check
# CMake defines the UNIX variable for Linux and other Unix-like systems
elseif(UNIX)
    # Define the final executable name for Linux (R-Type_Server - no extension)
    set(SERVER_OUTPUT_NAME "R-Type_Server")
    
    # The custom command to copy the executable (without .exe extension)
    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Linux/Unix)"
    )

# 3. Fallback (e.g., macOS, which is also UNIX but sometimes requires specific logic)
else()
    # Assume default executable name (no extension)
    set(SERVER_OUTPUT_NAME "R-Type_Server")

    add_custom_command(TARGET R-Type_Server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:R-Type_Server>
        ${CMAKE_SOURCE_DIR}/${SERVER_OUTPUT_NAME}
        COMMENT "Copying Server Executable to Root (Other OS)"
    )
endif()