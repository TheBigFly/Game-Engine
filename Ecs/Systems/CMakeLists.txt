file(GLOB_RECURSE SYSTEM_SOURCES "*.cpp") 

target_sources(RTypeECS PRIVATE ${SYSTEM_SOURCES})

target_include_directories(RTypeECS INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)