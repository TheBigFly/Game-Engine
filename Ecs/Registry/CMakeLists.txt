file(GLOB_RECURSE LIB_SOURCES "*.hpp" "*.cpp") 

add_library(RegistryLib STATIC ${LIB_SOURCES}) 

target_include_directories(RegistryLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)