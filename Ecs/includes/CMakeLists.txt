file(GLOB_RECURSE LIB_SOURCES "*.hpp") 

<<<<<<< HEAD
target_sources(IncludesLib INTERFACE ${SYS_HEADERS})

target_include_directories(IncludesLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
=======
target_sources(RTypeECS PRIVATE ${SYS_HEADERS})

target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
>>>>>>> dev
)