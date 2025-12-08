cmake_minimum_required(VERSION 3.14)

project(R-Type VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)


find_package(asio CONFIG REQUIRED)

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Ecs/Components)
add_subdirectory(Ecs/includes)
add_subdirectory(Ecs/Registry)
add_subdirectory(Ecs/Systems)
add_subdirectory(Network/Interface)
add_subdirectory(Network/Protocol)
add_subdirectory(Network/Asio)

add_subdirectory(Ecs)
# add_subdirectory(Network)
# add_subdirectory(Server)

set(SOURCES main.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE 
    RTypeECS 
    SFML::Graphics 
    SFML::Window 
    SFML::System 
    SFML::Audio 
    SFML::Network
    SystemsLib
    RegistryLib
    ComponentsLib
    IncludesLib
    InterfaceLib
    ProtocolLib
    AsioLib
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")

    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")

    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie de la dépendance : ${DLL}"
        )
    endforeach()
endif()

if(UNIX)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/lib")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/lib")

    file(GLOB LIBS_REL "${DIR_RELEASE}/*.so*" "${DIR_RELEASE}/*.dylib")
    file(GLOB LIBS_DBG "${DIR_DEBUG}/*.so*"   "${DIR_DEBUG}/*.dylib")

    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIB}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copying Unix Shared Lib: ${LIB}"
        )
    endforeach()
endif()