file(GLOB_RECURSE HEADER_FILES "*.hpp")


add_library(InterfaceLib STATIC ${SRC_FILES} ${HEADER_FILES})

target_include_directories(InterfaceLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(InterfaceLib PUBLIC AsioLib ProtocolLib)