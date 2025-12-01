cmake_minimum_required(VERSION 3.14)

project(RType VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS ON) 

set(FETCHCONTENT_BASE_DIR "${CMAKE_SOURCE_DIR}/extlibs")
set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

if(UNIX AND NOT APPLE)
    find_package(X11)
    if(NOT X11_FOUND)
        message(FATAL_ERROR "Dépendances manquantes sur Linux.")
    endif()
endif()

include(FetchContent)

FetchContent_Declare(
    sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.1
)

FetchContent_MakeAvailable(sfml)

set(SOURCES 
    main.cpp
    )

add_subdirectory(Ecs/Components)
add_subdirectory(Ecs/includes)
add_subdirectory(Ecs/Registry)
add_subdirectory(Ecs/Systems)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

set(PROJECT_LIBS
    sfml-graphics 
    sfml-window 
    sfml-system 
    sfml-audio 
    sfml-network
    SystemsLib      # Contient la logique des systèmes
    RegistryLib     # Contient la gestion des entités
    ComponentsLib   # Contient les .hpp des composants
    IncludesLib    # Contient les .hpp communs
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_LIBS})

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics>
        $<TARGET_FILE:sfml-window>
        $<TARGET_FILE:sfml-system>
        $<TARGET_FILE:sfml-audio>
        $<TARGET_FILE:sfml-network>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMENT "Copie des DLLs SFML..."
    )
    
    set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll")
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x86/openal32.dll")
    endif()
    
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${OPENAL_DLL}"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()