file(GLOB_RECURSE SRC_FILES "*.cpp")
file(GLOB_RECURSE HEADER_FILES "*.hpp")


add_library (ProtocolLib STATIC ${SRC_FILES} ${HEADER_FILES})

target_include_directories(ProtocolLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ProtocolLib PUBLIC AsioLib InterfaceLib)