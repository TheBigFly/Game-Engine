file(GLOB_RECURSE SYS_HEADERS "*.hpp")

add_library(IncludesLib INTERFACE)

target_include_directories(IncludesLib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}
)