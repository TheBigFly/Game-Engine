add_library(RTypeECS STATIC)

target_include_directories(RTypeECS PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(RTypeECS PROPERTIES LINKER_LANGUAGE CXX)

add_subdirectory(Components)
add_subdirectory(includes)
add_subdirectory(Registry)
add_subdirectory(Systems)

target_link_libraries(RTypeECS PRIVATE ClientLib)