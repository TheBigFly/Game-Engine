#include <asio.hpp>
#include <iostream>

using asio::ip::tcp;

int main() {
    try {
        asio::io_context io;
        tcp::socket socket(io);

        socket.connect(tcp::endpoint(asio::ip::make_address("127.0.0.1"), 5000));

        std::cout << "Connecté au serveur.\n";

        // Envoyer un message
        std::string msg = "Hello\n";
        asio::write(socket, asio::buffer(msg));

        // Lire la réponse
        char reply[1024];
        size_t n = socket.read_some(asio::buffer(reply));

        std::cout << "Réponse du serveur : " << std::string(reply, n) << "\n";
    } catch (std::exception &e) {
        std::cerr << "Erreur: " << e.what() << "\n";
    }
}
