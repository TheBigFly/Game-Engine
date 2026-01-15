cmake_minimum_required(VERSION 3.18)

project(R-Type VERSION 1.0 LANGUAGES CXX)

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0601)
    add_compile_definitions(WIN32_LEAN_AND_MEAN)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

option(ENABLE_COVERAGE "Active le code coverage (Debug mode recommandé)" OFF)

if(ENABLE_COVERAGE)
    if ("${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang" OR "${CMAKE_CXX_COMPILER_ID}" MATCHES "GNU")
        add_compile_options(--coverage)
        add_link_options(--coverage)
        message(STATUS "Code Coverage ACTIVE")
    else()
        message(WARNING "Coverage non supporté par ce compilateur (besoin de GCC ou Clang)")
    endif()
endif()

find_package(asio CONFIG REQUIRED)
find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Server)
add_subdirectory(Client)
add_subdirectory(Lib)

set(SOURCES Client/Main.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE
    RTypeECS SFML::Graphics SFML::Window SFML::System SFML::Audio SFML::Network
    InterfaceLib ProtocolLib RTypeNetworkLib ClientLib asio::asio RTypeLib
)

if(WIN32)
    set(DIR_RELEASE "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
    set(DIR_DEBUG   "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/debug/bin")
    file(GLOB DLLS_REL "${DIR_RELEASE}/*.dll")
    file(GLOB DLLS_DBG "${DIR_DEBUG}/*.dll")
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${DLL}" $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie DLL Main: ${DLL}"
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
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB}" $<TARGET_FILE_DIR:${PROJECT_NAME}>
            COMMENT "Copie Lib Unix Main: ${LIB}"
        )
    endforeach()
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_subdirectory(tests)

if(ENABLE_COVERAGE)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    
    add_custom_target(install_gcovr
        COMMAND ${Python3_EXECUTABLE} -m pip install gcovr
        COMMENT "Installation de gcovr..."
    )

add_custom_target(coverage
        COMMAND ${Python3_EXECUTABLE} -m gcovr 
            -r ${CMAKE_SOURCE_DIR} 
            --html-details -o coverage.html 
            
            -e "tests/"
            -e "build/"
            -e "build_tests/"
            -e ".git/"
            
            -e ".*vcpkg.*"
            -e ".*_deps.*"
            -e ".*CompilerId.*"
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Generation du rapport coverage.html..."
    )
endif()