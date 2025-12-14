/*
** EPITECH PROJECT, 2025
** RType
** File description:
** main
*/

#include "Client.hpp"
#include <string>

int main(int argc, char* argv[])
{
    std::string host = (argc > 1) ? argv[1] : "127.0.0.1";
    uint16_t port = (argc > 2) ? static_cast<uint16_t>(std::stoi(argv[2])) : 8080;

    Client client(host, port);

    client.run();
    return 0;
}