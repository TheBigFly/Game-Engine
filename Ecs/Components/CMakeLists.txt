file(GLOB_RECURSE HEADERS "*.hpp")

target_sources(RTypeECS PRIVATE ${HEADERS})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)