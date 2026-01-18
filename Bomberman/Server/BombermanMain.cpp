/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** Server Main
*/

#include <atomic>
#include <exception>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "LobbyManager.hpp"

std::atomic<bool> g_running(true);

void setupSignalHandlers(uint16_t port) { (void)port; }

uint16_t parsePort(int argc, char **argv) {
    uint16_t port = 8081;
    if (argc == 2) {
        try {
            int p = std::stoi(argv[1]);
            if (p < 0 || p > 65535) {
                throw std::runtime_error("Port out of range");
            }
            port = static_cast<uint16_t>(p);
        } catch (const std::exception &e) {
            std::cerr << "[Error] Invalid port: " << e.what() << ". Using default 8080."
                      << std::endl;
        }
    } else if (argc > 2) {
        throw std::runtime_error("Usage: " + std::string(argv[0]) + " [port]");
    }
    return port;
}

int launchServer(uint16_t port) {
    server::LobbyManager lobbyManager;

    if (!lobbyManager.start(port)) {
        std::cerr << "[Main] Failed to bind/start server on port " << port << std::endl;
        return 84;
    }

    setupSignalHandlers(port);

    std::cout << "[Bomberman] Server started on port " << port << std::endl;

    while (g_running && lobbyManager.isRunning()) {
        lobbyManager.poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    std::cout << "[Main] Shutting down services..." << std::endl;
    lobbyManager.stop();
    std::cout << "[Main] Goodbye." << std::endl;
    return 0;
}

int main(int argc, char **argv) {
    try {
        uint16_t port = 8080;
        try {
            port = parsePort(argc, argv);
        } catch (const std::exception &e) {
            std::cerr << e.what() << std::endl;
            return 84;
        }
        return launchServer(port);
    } catch (const std::exception &e) {
        std::cerr << "[Fatal Error] " << e.what() << std::endl;
        return 84;
    } catch (...) {
        std::cerr << "[Fatal Error] Unknown exception occurred" << std::endl;
        return 84;
    }
}