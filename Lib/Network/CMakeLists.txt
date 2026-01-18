cmake_minimum_required(VERSION 3.16)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(ASIO_LIB_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio/AsioNetworkFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio/AsioClient.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio/AsioServer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio/AsioTcpClient.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio/AsioTcpServer.cpp
)

add_subdirectory(Protocol)
add_subdirectory(Interface)

add_library(RTypeNetworkLib SHARED ${ASIO_LIB_SOURCES})

target_compile_definitions(RTypeNetworkLib PUBLIC ASIO_STANDALONE)

if(WIN32)
    target_link_libraries(RTypeNetworkLib PUBLIC
        ProtocolLib
        InterfaceLib
        asio::asio
        Threads::Threads
        ws2_32
        mswsock
    )
endif()

if(UNIX)
    target_link_libraries(RTypeNetworkLib PUBLIC
        ProtocolLib
        InterfaceLib
        asio::asio
        Threads::Threads
    )
endif()

target_include_directories(RTypeNetworkLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Interface
    ${CMAKE_CURRENT_SOURCE_DIR}/Protocol
    ${CMAKE_CURRENT_SOURCE_DIR}/Asio
)