file(GLOB_RECURSE LIB_SOURCES "*.hpp" "*.cpp") 

<<<<<<< HEAD
add_library(RegistryLib STATIC ${LIB_SOURCES}) 

target_include_directories(RegistryLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)
=======
target_sources(RTypeECS PRIVATE ${SRC_FILES} ${HEADER_FILES})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)
>>>>>>> dev
