#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <csignal>
#include <string>
#include "../Network/Asio/AsioNetworkFactory.hpp"

std::atomic<bool> g_running(true);

void signalHandler(int signum) {
    (void)signum;
    std::cout << "\n[System] Interrupt signal (" << signum << ") received. Stopping..." << std::endl;
    g_running = false;
}

void setupSignalHandlers(uint16_t port) {
    std::cout << "[Main] Server successfully started on port " << port << std::endl;
    std::cout << "[Main] Press Ctrl+C to stop." << std::endl;
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);
}

uint16_t parsePort(int argc, char** argv) {
    uint16_t port = 8080;
    if (argc == 2) {
        try {
            int p = std::stoi(argv[1]);
            if (p < 0 || p > 65535) {
                throw std::out_of_range("Port out of range");
            }
            port = static_cast<uint16_t>(p);
        } catch (const std::exception& e) {
            std::cerr << "[Error] Invalid port: " << e.what() << ". Using default 8080." << std::endl;
        }
    } else if (argc > 2) {
        throw std::runtime_error("Usage: " + std::string(argv[0]) + " [port]");
    }
    return port;
}

int launchServer(uint16_t port) {
    auto factory = std::make_unique<network::AsioNetworkFactory>();    
    auto server = factory->createTcpServer(); 

    if (!server) {
        std::cerr << "[Main] Failed to create TCP server instance." << std::endl;
        return 84;
    }

    if (!server->start(port)) {
        std::cerr << "[Main] Failed to bind/start server on port " << port << std::endl;
        return 84;
    }

    setupSignalHandlers(port);

    while (g_running && server->isRunning()) {
        server->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    std::cout << "[Main] Shutting down services..." << std::endl;
    server->stop();
    std::cout << "[Main] Goodbye." << std::endl;
    return 0;
}

int main(int argc, char** argv) {
    try {
        uint16_t port = 8080;
        
        try {
            port = parsePort(argc, argv);
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
            return 84;
        }

        return launchServer(port);

    } catch (const std::exception& e) {
        std::cerr << "[Main] Fatal Error: " << e.what() << std::endl;
        return 84;
    } catch (...) {
        std::cerr << "[Main] Unknown Fatal Error." << std::endl;
        return 84;
    }

    return 0;
}
