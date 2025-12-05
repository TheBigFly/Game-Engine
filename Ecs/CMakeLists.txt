# Define the library target
add_library(RTypeECS STATIC)

# Allow the library to include its own headers easily
target_include_directories(RTypeECS PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Add sub-modules which will populate RTypeECS with sources
add_subdirectory(Components)
add_subdirectory(includes)
add_subdirectory(Registry)
add_subdirectory(Systems)