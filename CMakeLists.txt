cmake_minimum_required(VERSION 3.14)

project(R-Type VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_SHARED_LIBS OFF)

# Asio (header-only networking library)
find_package(asio CONFIG REQUIRED)

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System Audio Network)

add_subdirectory(Ecs)
add_subdirectory(Server)
add_subdirectory(Network)
add_subdirectory(Client)

set(SOURCES Client/Main.cpp)

# WIN32 removed to keep console output for debugging
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE
    RTypeECS
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
    SFML::Network
    InterfaceLib
    ProtocolLib
    RTypeNetworkLib
    ClientLib
    asio::asio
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
            COMMENT "Copie de la dÃ©pendance : ${DLL}"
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

# ... (Ton code existant reste au dessus) ...

# ==============================================================================
#                               UNIT TESTING
# ==============================================================================

enable_testing()

# 1. Télécharger et intégrer GoogleTest automatiquement
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Force GTest à utiliser les DLLs partagées (important pour Windows/VCPKG)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 2. Créer l'exécutable de Test
# Crée un dossier "tests" à la racine et mets-y un fichier "UnitTests.cpp"
add_executable(r-type_tests tests/UnitTests.cpp
    tests/UnitTests_Registry.cpp 
    tests/UnitTests_SparseArray.cpp
    )

# 3. Lier les bibliothèques
target_link_libraries(r-type_tests PRIVATE
    GTest::gtest_main   # Le main() est fourni par GTest
    GTest::gmock        # Pour les mocks si besoin
    
    # Tes bibliothèques à tester
    RTypeECS
    ProtocolLib
    RTypeNetworkLib
    # InterfaceLib (Si tu as de la logique pure dedans, sinon évite de tester le GUI)
    
    # Dépendances tiers (nécessaire si tes libs les utilisent dans les headers)
    asio::asio
    SFML::System
    SFML::Network
)

# 4. Intégration à CTest (pour lancer les tests via la commande "ctest")
include(GoogleTest)
gtest_discover_tests(r-type_tests)

# ==============================================================================
#                       COPIE DES DLLs POUR LES TESTS
# ==============================================================================
# (On doit refaire la copie des DLLs pour l'exécutable de test, 
#  sinon il plantera au lancement sur Windows)

if(WIN32)
    foreach(DLL ${DLLS_REL} ${DLLS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${DLL}"
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie DLL pour Tests: ${DLL}"
        )
    endforeach()
endif()

if(UNIX)
    foreach(LIB ${LIBS_REL} ${LIBS_DBG})
        add_custom_command(TARGET r-type_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${LIB}"
            $<TARGET_FILE_DIR:r-type_tests>
            COMMENT "Copie Lib Unix pour Tests: ${LIB}"
        )
    endforeach()
endif()