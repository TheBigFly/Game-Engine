/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** GraphicalLibrary
*/

#include "GraphicalLibrary.hpp"
#include "DrawableTextures.hpp"

namespace graphical_rtype {

struct GraphicalLibrary::Graphical_Impl {
    sf::RenderWindow display_window;
    sf::Event event;
    sf::Font font;
};

GraphicalLibrary::GraphicalLibrary()
{
}

GraphicalLibrary::~GraphicalLibrary()
{
}

void GraphicalLibrary::createWindow(int height, int width, std::string title)
{
    sf::Font font;

    font.loadFromFile("arial.ttf");
    this->impl->font = font;
    this->impl->display_window.create(sf::VideoMode{width, height}, title);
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
    sf::Sprite sprite_from_texture(texture.get_texture());
    sprite_from_texture.setPosition(pos_x, pos_y);
    this->impl->display_window.draw(sprite_from_texture);

}

void GraphicalLibrary::drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height, int rect_height, int rect_width, int left_corner_widht, int left_corner_height, float scale)
{
    DrawableTextures texture(sprite);

    sf::Sprite sprite_from_texture(texture.get_texture());
    sprite_from_texture.setPosition(pos_x, pos_y);
    sprite_from_texture.setTextureRect(sf::IntRect{0,0,rect_width, rect_height});
    sprite_from_texture.setScale({scale, scale});
    this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawText(std::string text, float pos_x, float pos_y, float scale)
{
    sf::Text drawtext;

    drawtext.setString(text);
    drawtext.setPosition({pos_x, pos_y});
    drawtext.setFont(this->impl->font);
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
    if (std::isalpha(key)) {
        return sf::Keyboard::isKeyPressed(sf::Keyboard::Key(key - 'A'));
    }
    if (std::isdigit(key)) {
        return sf::Keyboard::isKeyPressed(sf::Keyboard::Key(sf::Keyboard::Num0 + (key - '0')));
    }
    if (key == ' ') {
        return sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    }
}

}