file(GLOB_RECURSE REGISTRY_SOURCES "*.cpp") 

target_sources(RTypeECS PRIVATE ${REGISTRY_SOURCES})

target_include_directories(RTypeECS INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}
)