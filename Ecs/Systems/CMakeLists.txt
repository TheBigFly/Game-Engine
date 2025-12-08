file(GLOB_RECURSE SRC_FILES "*.cpp")
file(GLOB_RECURSE HEADER_FILES "*.hpp")

target_sources(RTypeECS PRIVATE ${SRC_FILES} ${HEADER_FILES})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)