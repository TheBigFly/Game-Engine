file(GLOB_RECURSE HEADERS "*.hpp")

# Add sources to the main library defined in the parent folder
target_sources(RTypeECS PRIVATE ${HEADERS})

# Expose this folder's headers to anyone using RTypeECS
target_include_directories(RTypeECS PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/Manager
)