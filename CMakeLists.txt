cmake_minimum_required(VERSION 3.14)

project(RType VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS ON) 

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Ecs/Components)
add_subdirectory(Ecs/includes)
add_subdirectory(Ecs/Registry)
add_subdirectory(Ecs/Systems)

set(SOURCES 
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

set(PROJECT_LIBS
    SFML::Graphics 
    SFML::Window 
    SFML::System 
    SFML::Audio 
    SFML::Network
    SystemsLib
    RegistryLib
    ComponentsLib
    IncludesLib
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_LIBS})

# --- COPIE ROBUSTE DES DLLs (Release ET Debug) ---
if(WIN32)
    # 1. On définit les deux dossiers possibles (Release et Debug)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")

    # 2. On scanne les deux dossiers
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")

    # 3. On fusionne les listes et on copie tout
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie de la dépendance : ${DLL}"
        )
    endforeach()
endif()