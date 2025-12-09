<<<<<<< HEAD
file(GLOB_RECURSE LIB_SOURCES "*.hpp" "*.cpp") 

add_library(ComponentsLib STATIC ${LIB_SOURCES}) 

target_include_directories(ComponentsLib PUBLIC 
=======
file(GLOB_RECURSE HEADERS "*.hpp")

target_sources(RTypeECS PRIVATE ${HEADERS})

target_include_directories(RTypeECS PUBLIC 
>>>>>>> dev
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)