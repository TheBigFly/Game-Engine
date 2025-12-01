file(GLOB_RECURSE SYS_HEADERS "*.hpp")

add_library(ComponentsLib INTERFACE)

target_sources(ComponentsLib INTERFACE ${SYS_HEADERS})

target_include_directories(ComponentsLib INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)