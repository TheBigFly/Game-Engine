file(GLOB_RECURSE LIB_SOURCES "*.hpp" "*.cpp") 

<<<<<<< HEAD
add_library(SystemsLib STATIC ${LIB_SOURCES}) 

target_include_directories(SystemsLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
=======
target_sources(RTypeECS PRIVATE ${SRC_FILES} ${HEADER_FILES})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
>>>>>>> dev
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)