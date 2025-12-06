add_library(RTypeECS STATIC)

target_include_directories(RTypeECS PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(Components)
add_subdirectory(includes)
add_subdirectory(Registry)
add_subdirectory(Systems)