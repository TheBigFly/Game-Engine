cmake_minimum_required(VERSION 3.16)

project(R-Type VERSION ${VERSION})

set(ASIO_LIB_SOURCES
    Asio/AsioClient.cpp
    Asio/AsioServer.cpp
)

add_library(AsioLib SHARED ${ASIO_LIB_SOURCES})

target_compile_definitions(AsioLib PUBLIC ASIO_STANDALONE) 

target_link_libraries(AsioLib PUBLIC asio::asio) 

target_link_libraries(AsioLib PUBLIC Threads::Threads)

target_include_directories(AsioLib 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/Interface
        ${CMAKE_CURRENT_SOURCE_DIR}/Protocol
        ${CMAKE_CURRENT_SOURCE_DIR}/Asio
)