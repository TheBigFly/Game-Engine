file(GLOB_RECURSE SYS_HEADERS "*.hpp")

target_sources(RTypeECS PRIVATE ${SYS_HEADERS})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)