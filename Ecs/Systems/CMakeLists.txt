file(GLOB_RECURSE SRC_FILES "*.cpp")
file(GLOB_RECURSE HEADER_FILES "*.hpp")


add_library(SystemsLib STATIC ${SRC_FILES} ${HEADER_FILES})

target_include_directories(SystemsLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)

target_link_libraries(SystemsLib PUBLIC ComponentsLib IncludesLib ClientLib)