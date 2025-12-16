/*
** EPITECH PROJECT, 2025
** RType
** File description:
** main
*/

#include "Client.hpp"
#include <string>
#include <iostream>

int main(int argc, char* argv[])
{
    try {
        std::cout << "R-Type Client Starting..." << std::endl;

        std::string host = (argc > 1) ? argv[1] : "127.0.0.1";
        uint16_t port = (argc > 2) ? static_cast<uint16_t>(std::stoi(argv[2])) : 8080;

        std::cout << "Creating client for " << host << ":" << port << std::endl;

        Client client(host, port);

        std::cout << "Client created, running..." << std::endl;

        client.run();

        std::cout << "Client finished normally" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error" << std::endl;
        return 1;
    }
}