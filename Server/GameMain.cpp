/*
#include "RTypeServer.hpp"
#include "../Network/Asio/AsioNetworkFactory.hpp"

#include <iostream>
#include <sstream>
#include <chrono>
#include <thread>
#include <csignal>
#include <cstdlib>

static bool g_running = true;

void signalHandler(int signum) {
    std::cout << "\n[Main] Received signal " << signum << ", shutting down..." << std::endl;
    g_running = false;
}

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [options]\n"
              << "Options:\n"
              << "  --port <port>        UDP port to listen on (default: 4242)\n"
              << "  --players <names>    Comma-separated list of player names\n"
              << "  --seed <seed>        Random seed for level generation (default: 0 = random)\n"
              << "  --level <id>         Level ID to play (default: 1)\n"
              << "  --help               Show this help message\n"
              << "\nExamples:\n"
              << "  " << programName << " --port 4242\n"
              << "  " << programName << " --port 4242 --players \"Alice,Bob,Charlie\" --level 1\n"
              << "  " << programName << " --port 4242 --seed 12345\n"
              << std::endl;
}

std::vector<std::string> parsePlayerNames(const std::string& input) {
    std::vector<std::string> names;
    std::stringstream ss(input);
    std::string name;
    while (std::getline(ss, name, ',')) {
        size_t start = name.find_first_not_of(" \t");
        size_t end = name.find_last_not_of(" \t");
        if (start != std::string::npos && end != std::string::npos) {
            names.push_back(name.substr(start, end - start + 1));
        }
    }
    return names;
}

int main(int argc, char* argv[]) {
    uint16_t port = 4242;
    std::vector<std::string> playerNames;
    uint32_t seed = 0;
    uint8_t levelId = 1;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        else if (arg == "--port" && i + 1 < argc) {
            port = static_cast<uint16_t>(std::atoi(argv[++i]));
        }
        else if (arg == "--players" && i + 1 < argc) {
            playerNames = parsePlayerNames(argv[++i]);
        }
        else if (arg == "--seed" && i + 1 < argc) {
            seed = static_cast<uint32_t>(std::atoi(argv[++i]));
        }
        else if (arg == "--level" && i + 1 < argc) {
            levelId = static_cast<uint8_t>(std::atoi(argv[++i]));
        }
        else {
            std::cerr << "Unknown argument: " << arg << std::endl;
            printUsage(argv[0]);
            return 2;
        }
    }

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    std::cout << "R-TYPE GAME SERVER" << std::endl;
    std::cout << "Port: " << port << std::endl;
    std::cout << "Level: " << (int)levelId << std::endl;
    std::cout << "Seed: " << (seed == 0 ? "random" : std::to_string(seed)) << std::endl;
    if (!playerNames.empty()) {
        std::cout << "Expected players: ";
        for (size_t i = 0; i < playerNames.size(); ++i) {
            std::cout << playerNames[i];
            if (i < playerNames.size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "Expected players: any (waiting for at least 1)" << std::endl;
    }
    std::cout << "========================================" << std::endl;

    network::AsioNetworkFactory factory;
    rtype::RTypeServer server(factory);

    if (!playerNames.empty()) server.setExpectedPlayers(playerNames);
    server.setLevel(levelId);
    server.setSeed(seed);

    if (!server.start(port)) {
        std::cerr << "[Main] Failed to start server on port " << port << std::endl;
        return 2;
    }

    std::cout << "[Main] Server started, waiting for players..." << std::endl;

    auto lastTime = std::chrono::steady_clock::now();
    const auto targetFrameTime = std::chrono::microseconds(1000000 / rtype::config::TICK_RATE);

    while (g_running && server.isRunning()) {
        auto now = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;

        server.update(deltaTime);

        auto frameEnd = std::chrono::steady_clock::now();
        auto frameTime = frameEnd - now;
        if (frameTime < targetFrameTime) {
            std::this_thread::sleep_for(targetFrameTime - frameTime);
        }
    }

    server.stop();

    switch (server.getState()) {
        case rtype::GameState::VICTORY:
            std::cout << "[Main] Game ended: VICTORY" << std::endl;
            return 0;
        case rtype::GameState::DEFEAT:
            std::cout << "[Main] Game ended: DEFEAT" << std::endl;
            return 1;
        case rtype::GameState::ENDED:
            std::cout << "[Main] Game ended normally" << std::endl;
            return 0;
        default:
            std::cout << "[Main] Game interrupted" << std::endl;
            return 3;
    }
}
*/