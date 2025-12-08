#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    std::cout << "Lancement de RType (Test SFML 3)..." << std::endl;

    sf::RenderWindow window(sf::VideoMode({800, 600}), "RType - Test Window");
    
    window.setFramerateLimit(60);

    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Green);

    shape.setPosition({375.f, 275.f});

    while (window.isOpen()) {

        while (const auto event = window.pollEvent()) {
            
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear();
        window.draw(shape);
        window.display();
    }

    return 0;
}