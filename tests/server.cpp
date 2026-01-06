#include <asio.hpp>
#include <iostream>

using asio::ip::tcp;

void session(std::shared_ptr<tcp::socket> socket) {
    auto buffer = std::make_shared<std::array<char, 1024>>();

    socket->async_read_some(
        asio::buffer(*buffer), [socket, buffer](std::error_code ec, std::size_t length) {
            if (!ec) {
                std::cout << "Reçu: " << std::string(buffer->data(), length) << "\n";

                // Répondre au client
                std::string reply = "OK\n";
                asio::async_write(*socket, asio::buffer(reply),
                                  [socket](std::error_code, std::size_t) {});
            }
        });
}

int main() {
    try {
        asio::io_context io;
        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 5000));

        std::cout << "Serveur en écoute sur le port 5000...\n";

        std::function<void()> do_accept = [&]() {
            auto socket = std::make_shared<tcp::socket>(io);
            acceptor.async_accept(*socket, [&, socket](std::error_code ec) {
                if (!ec) {
                    session(socket);
                }
                do_accept(); // Continuer d'accepter
            });
        };

        do_accept();
        io.run();
    } catch (std::exception &e) {
        std::cerr << "Erreur: " << e.what() << "\n";
    }
}

/*g++ server.cpp -o server -pthread -I/path/vers/asio/include
g++ client.cpp -o client -pthread -I/path/vers/asio/include
./server
./client

sudo apt install libasio-dev
g++ server.cpp -o server -pthread
g++ client.cpp -o client -pthread


*/
