file(GLOB_RECURSE SRC_FILES "*.cpp")
file(GLOB_RECURSE HEADER_FILES "*.hpp")


add_library(RegistryLib STATIC ${SRC_FILES} ${HEADER_FILES})

target_include_directories(RegistryLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(RegistryLib PUBLIC SystemsLib IncludesLib)