add_library(RTypeECS INTERFACE)

set_target_properties(RTypeECS PROPERTIES LINKER_LANGUAGE CXX)

target_include_directories(RTypeECS INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(Components)
add_subdirectory(includes)
add_subdirectory(Registry)
add_subdirectory(Systems)
