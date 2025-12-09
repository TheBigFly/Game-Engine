/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** GraphicalLibrary
*/

#include "GraphicalLibrary.hpp"
#include "DrawableTextures.hpp"
#include <iostream>
#include <memory>
#include <cctype> // Pour std::isalpha, std::isdigit, std::toupper
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>


namespace graphical_rtype {

// Définition de la structure PIMPL
struct GraphicalLibrary::Graphical_Impl {
    sf::RenderWindow display_window;
    std::optional<sf::Event> event; // Maintenant optionnel
    sf::Font font;

    Graphical_Impl() = default; // Peut être default car optional n'est pas un problème.
};

// Initialisation de l'implémentation PIMPL
GraphicalLibrary::GraphicalLibrary() : impl(std::make_unique<Graphical_Impl>())
{
}

// CORRECTION PIMPL : Définition du destructeur. 
// Le destructeur de std::unique_ptr est appelé ici, où Graphical_Impl est complet.
GraphicalLibrary::~GraphicalLibrary() = default;


void GraphicalLibrary::createWindow(int width, int height, std::string title)
{
    // CORRECTION 2: Forcer l'argument en std::string (et gestion d'erreur)
    if (!this->impl->font.openFromFile(std::string("arial.ttf"))) {
        std::cerr << "Erreur: Impossible de charger la police arial.ttf." << std::endl;
    }
    
    // CORRECTION 3: sf::VideoMode doit être construit avec sf::Vector2u
    this->impl->display_window.create(sf::VideoMode(sf::Vector2u(width, height)), title);
}

void GraphicalLibrary::display_game_window()
{
    this->impl->display_window.display();
}

void GraphicalLibrary::clearWindow()
{
    this->impl->display_window.clear(sf::Color::Black);
}

void GraphicalLibrary::drawSprite(DrawableTextures texture, float pos_x, float pos_y)
{
    // La correction de get_texture() permet ceci :
    sf::Sprite sprite_from_texture(texture.get_texture());
    
    // CORRECTION 4: setPosition doit être appelé avec sf::Vector2f
    sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));
    
    this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height, int rect_height, int rect_width, int left_corner_widht, int left_corner_height, float scale)
{
    DrawableTextures texture(sprite);

    // La correction de get_texture() permet ceci :
    sf::Sprite sprite_from_texture(texture.get_texture());

    // CORRECTION 4: setPosition doit être appelé avec sf::Vector2f
    sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));

    // CORRECTION 5: setTextureRect doit être appelé avec des sf::Vector2i pour la position et la taille
    sprite_from_texture.setTextureRect(
        sf::IntRect(
            sf::Vector2i(0, 0),                       // Position (x, y)
            sf::Vector2i(rect_width, rect_height)     // Taille (width, height)
        )
    );

    sprite_from_texture.setScale(sf::Vector2f(scale, scale));
    this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawText(std::string text, float pos_x, float pos_y, float scale)
{
    // CORRECTION 6: sf::Text doit être construit avec la font
    sf::Text drawtext(this->impl->font, text); 

    // CORRECTION 4: setPosition doit être appelé avec sf::Vector2f
    drawtext.setPosition(sf::Vector2f(pos_x, pos_y));
    
    // CORRECTION 4: setScale doit être appelé avec sf::Vector2f
    drawtext.setScale(sf::Vector2f(scale, scale)); 

    this->impl->display_window.draw(drawtext);
}

std::pair<int , int> GraphicalLibrary::getMousePosition()
{
    sf::Vector2i mouse_position = sf::Mouse::getPosition(this->impl->display_window);
    std::pair<int , int> position;
    position.first = mouse_position.x;
    position.second = mouse_position.y;
    return position;
}

bool GraphicalLibrary::isBeingPressed(int key)
{
    // CORRECTION 7: Effectuer l'arithmétique sur des entiers (int) avant de caster en Key
    if (std::isalpha(key)) {
        return sf::Keyboard::isKeyPressed(
            sf::Keyboard::Key(
                (int)sf::Keyboard::Key::A + (std::toupper(key) - 'A')
            )
        );
    }
    if (std::isdigit(key)) {
        return sf::Keyboard::isKeyPressed(
            sf::Keyboard::Key(
                (int)sf::Keyboard::Key::Num0 + (key - '0')
            )
        );
    }
    if (key == ' ') {
        return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
    }
    return false;
}

} // namespace graphical_rtype