/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** GraphicalLibrary
*/

#include "GraphicalLibrary.hpp"
#include "DrawableTextures.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <cctype>
#include <iostream>
#include <memory>

namespace graphical_rtype {

struct GraphicalLibrary::Graphical_Impl {
  sf::RenderWindow display_window;
  std::optional<sf::Event> event;
  sf::Font font;

  Graphical_Impl() = default;
};

GraphicalLibrary::GraphicalLibrary() : impl(std::make_unique<Graphical_Impl>()) {}

GraphicalLibrary::~GraphicalLibrary() = default;

void GraphicalLibrary::createWindow(int width, int height, std::string title) {
  bool fontLoaded = false;

  if (this->impl->font.openFromFile("arial.ttf")) {
    fontLoaded = true;
  } else if (this->impl->font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) {
    fontLoaded = true;
  } else if (this->impl->font.openFromFile("/Library/Fonts/Arial.ttf")) {
    fontLoaded = true;
  } else if (this->impl->font.openFromFile("/System/Library/Fonts/Courier.dfont")) {
    fontLoaded = true;
  }

  if (!fontLoaded) {
    std::cerr << "Erreur: Impossible de charger une police. Le texte ne sera pas affichÃ©."
              << std::endl;
  }

  this->impl->display_window.create(sf::VideoMode(sf::Vector2u(width, height)), title);
}

void GraphicalLibrary::display_game_window() { this->impl->display_window.display(); }

void GraphicalLibrary::clearWindow() { this->impl->display_window.clear(sf::Color::Black); }

void GraphicalLibrary::drawSprite(DrawableTextures texture, float pos_x, float pos_y) {
  sf::Sprite sprite_from_texture(texture.get_texture());

  sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));

  this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawSprite(std::string sprite, float pos_x, float pos_y, int width,
                                  int height, int rect_height, int rect_width,
                                  int left_corner_widht, int left_corner_height, float scale,
                                  int nb_sprites, int current_sprite) {
  DrawableTextures texture(sprite);

  sf::Sprite sprite_from_texture(texture.get_texture());

  sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));
  sprite_from_texture.setTextureRect(
      sf::IntRect(sf::Vector2i(left_corner_widht * current_sprite, left_corner_height), sf::Vector2i(rect_width, rect_height)));


  sf::Vector2u win = this->impl->display_window.getSize();
  float targetW = win.x * 0.05f;
  float targetH = win.y * 0.05f;

  float scaleX = targetW / rect_width;
  float scaleY = targetH / rect_height;
  float wX = rect_width * scaleX;
  float hX = rect_height * scaleX;
  float wY = rect_width * scaleY;
  float hY = rect_height * scaleY;
  float errorX = std::abs(wX - targetW) + std::abs(hX - targetH);
  float errorY = std::abs(wY - targetW) + std::abs(hY - targetH);
  float the_scale = (errorX < errorY) ? scaleX : scaleY;
  sprite_from_texture.setScale(sf::Vector2f(the_scale, the_scale));
  this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawText(std::string text, float pos_x, float pos_y, float scale) {
  if (!this->impl->font.hasGlyph('A')) {
    return;
  }

  sf::Text drawtext(this->impl->font, text);

  drawtext.setCharacterSize(static_cast<unsigned int>(24 * scale));

  drawtext.setFillColor(sf::Color::White);

  drawtext.setPosition(sf::Vector2f(pos_x, pos_y));

  this->impl->display_window.draw(drawtext);
}

std::pair<int, int> GraphicalLibrary::getMousePosition() {
  sf::Vector2i mouse_position = sf::Mouse::getPosition(this->impl->display_window);
  std::pair<int, int> position;
  position.first = mouse_position.x;
  position.second = mouse_position.y;
  return position;
}

bool GraphicalLibrary::isBeingPressed(int key) {
  if (!this->impl->display_window.hasFocus()) {
    return false;
  }

  if (std::isalpha(key)) {
    return sf::Keyboard::isKeyPressed(
        sf::Keyboard::Key((int)sf::Keyboard::Key::A + (std::toupper(key) - 'A')));
  }
  if (std::isdigit(key)) {
    return sf::Keyboard::isKeyPressed(
        sf::Keyboard::Key((int)sf::Keyboard::Key::Num0 + (key - '0')));
  }
  if (key == ' ') {
    return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
  }

  switch (key) {
    case 36:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape);
    case 58:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
    case 57:
    case 49:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
    case 59:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Backspace);
    case 11:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L);
    case 13:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    case 0:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
    case 1:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    case 2:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    case 126:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
    case 123:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    case 125:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
    case 124:
      return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
    default:
      if (key >= 0 && key <= 25) {
        if (key == 13 || key == 0 || key == 1 || key == 2) {
          return false;
        }
        return sf::Keyboard::isKeyPressed(sf::Keyboard::Key((int)sf::Keyboard::Key::A + key));
      }
      return false;
  }

  return false;
}

bool GraphicalLibrary::isOpen() const { return this->impl->display_window.isOpen(); }

void GraphicalLibrary::pollEvents() {
  while (auto event = this->impl->display_window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) {
      this->impl->display_window.close();
    }
  }
}

void GraphicalLibrary::closeWindow() { this->impl->display_window.close(); }

bool GraphicalLibrary::isMouseButtonPressed(int button) {
  if (!this->impl->display_window.hasFocus()) {
    return false;
  }

  if (button == 0) {
    return sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
  } else if (button == 1) {
    return sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
  }
  return false;
}

} // namespace graphical_rtype