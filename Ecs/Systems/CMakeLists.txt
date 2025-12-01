file(GLOB_RECURSE SYS_HEADERS "*.hpp")

add_library(SystemsLib INTERFACE)

target_sources(SystemsLib INTERFACE ${SYS_HEADERS})

target_include_directories(SystemsLib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)