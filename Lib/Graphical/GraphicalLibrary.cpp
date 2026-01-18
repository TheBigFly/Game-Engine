/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** GraphicalLibrary
*/

#include <cctype>
#include <iostream>
#include <list>
#include <memory>
#include <unordered_map>

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>

// #include "DrawableTextures.hpp"
#include "GameSettings.hpp"
#include "GraphicalLibrary.hpp"

namespace graphical_rtype {

struct GraphicalLibrary::Graphical_Impl {
    sf::RenderWindow display_window;
    std::optional<sf::Event> event;
    sf::Font font;
    std::unordered_map<std::string, sf::Texture> textureCache;
    sf::SoundBuffer Shootbuffer;
    sf::SoundBuffer keypress;
    sf::SoundBuffer Bombbuffer;
    std::list<sf::Sound> sounds;
    sf::Music music;
    sf::View view;
    bool music_ok;
    Graphical_Impl() = default;
};

GraphicalLibrary::GraphicalLibrary() : impl(std::make_unique<Graphical_Impl>()) {}

void GraphicalLibrary::play_music(std::string path) {
    if (!this->impl->music.openFromFile(path)) {
        this->impl->music_ok = false;
        std::cout << "Failed to load: " << path << std::endl;
        return;
    }
    this->impl->music.setLooping(true);
    this->impl->music.play();
    this->impl->music_ok = true;
    return;
}

void GraphicalLibrary::stop_music() {
    if (this->impl->music_ok == true) {
        this->impl->music.stop();
    }
    this->impl->music_ok = false;
    return;
}

void GraphicalLibrary::playShoot() {
    impl->sounds.emplace_back(impl->Shootbuffer);
    impl->sounds.back().setVolume(30.0f);
    impl->sounds.back().play();
}

void GraphicalLibrary::playBomb() {
    impl->sounds.emplace_back(impl->Bombbuffer);
    impl->sounds.back().setVolume(30.0f);
    impl->sounds.back().play();
}

void GraphicalLibrary::playKey() {
    impl->sounds.emplace_back(impl->keypress);
    impl->sounds.back().setVolume(42.f);
    impl->sounds.back().play();
}

void GraphicalLibrary::soundUpdate() {
    for (auto it = impl->sounds.begin(); it != impl->sounds.end();) {
        if (it->getStatus() == sf::Sound::Status::Stopped)
            it = impl->sounds.erase(it);
        else
            ++it;
    }
}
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
    if (!this->impl->Shootbuffer.loadFromFile("R-type/Client/Assets/sounds/shoot.wav")) {
        std::cerr << "Erreur : impossible de charger shoot.wav\n";
    }
    if (!this->impl->keypress.loadFromFile("R-type/Client/Assets/sounds/Button_sound.wav")) {
        std::cerr << "Erreur : impossible de charger Button_sound.wav\n";
    }
    if (!this->impl->Bombbuffer.loadFromFile("Bomberman/Client/Assets/sounds/Boom.wav")) {
        std::cerr << "Erreur : impossible de charger Boom.wav\n";
    }
    this->impl->view.setSize(sf::Vector2f(800.f, 600.f));
    this->impl->view.setCenter(sf::Vector2f(400.f, 300.f));
    this->impl->display_window.setView(this->impl->view);
}

void GraphicalLibrary::display_game_window() { this->impl->display_window.display(); }

void GraphicalLibrary::clearWindow() { this->impl->display_window.clear(sf::Color::Black); }

// void GraphicalLibrary::drawSprite(DrawableTextures texture, float pos_x, float pos_y) {
//     sf::Sprite sprite_from_texture(texture.get_texture());
//
//     sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));
//
//     // Apply colorblind filter
//     auto mode = GameSettings::getInstance().getColorblindMode();
//     if (mode != ColorblindMode::NONE) {
//         int r = 255, g = 255, b = 255;
//         GameSettings::getInstance().adjustColor(r, g, b);
//         sprite_from_texture.setColor(sf::Color(r, g, b));
//     }
//
//     this->impl->display_window.draw(sprite_from_texture);
// }

void GraphicalLibrary::drawSprite(std::string sprite, float pos_x, float pos_y, int width,
                                  int height, int rect_height, int rect_width,
                                  int left_corner_widht, int left_corner_height, float scale,
                                  int nb_sprites, int current_sprite, float text_scale) {
    auto &cache = this->impl->textureCache;
    if (cache.find(sprite) == cache.end()) {
        sf::Texture tex;
        if (!tex.loadFromFile(sprite)) {
            std::cerr << "Failed to load texture: " << sprite << std::endl;
            return;
        }
        cache[sprite] = std::move(tex);
    }

    sf::Sprite sprite_from_texture(cache[sprite]);

    sprite_from_texture.setPosition(sf::Vector2f(pos_x, pos_y));
    sprite_from_texture.setTextureRect(sf::IntRect(
        sf::Vector2i(left_corner_widht + (rect_width * (current_sprite - 1)), left_corner_height),
        sf::Vector2i(rect_width, rect_height)));

    // Apply colorblind filter
    auto mode = GameSettings::getInstance().getColorblindMode();
    if (mode != ColorblindMode::NONE) {
        int r = 255, g = 255, b = 255;
        GameSettings::getInstance().adjustColor(r, g, b);
        sprite_from_texture.setColor(sf::Color(r, g, b));
    }

    sf::Vector2u win = this->impl->display_window.getSize();

    if (nb_sprites == 0) {
        float targetW = 800.0 * scale;
        float targetH = 600.0 * scale;
        float scaleX = targetW / rect_width;
        float scaleY = targetH / rect_height;
        sprite_from_texture.setScale(sf::Vector2f(scaleX, text_scale));
        this->impl->display_window.draw(sprite_from_texture);
        return;
    }
    if (scale == -1) {
        float scaleX = static_cast<float>(width) / static_cast<float>(rect_width);
        float scaleY = static_cast<float>(height) / static_cast<float>(rect_height);
        sprite_from_texture.setScale(sf::Vector2f(scaleX, scaleY));
        this->impl->display_window.draw(sprite_from_texture);
        return;
    }
    float targetW = 800.0 * scale;
    float targetH = 600.0 * scale;

    float scaleX = targetW / rect_width;
    float the_scale = scaleX;
    sprite_from_texture.setScale(sf::Vector2f(the_scale, the_scale));
    this->impl->display_window.draw(sprite_from_texture);
}

void GraphicalLibrary::drawText(std::string text, float pos_x, float pos_y, float scale, int r,
                                int g, int b) {
    if (!this->impl->font.hasGlyph('A')) {
        return;
    }

    // Apply colorblind adjustment
    GameSettings::getInstance().adjustColor(r, g, b);

    sf::Text drawtext(this->impl->font, text);

    drawtext.setCharacterSize(static_cast<unsigned int>(24 * scale));

    drawtext.setFillColor(sf::Color(r, g, b));

    drawtext.setPosition(sf::Vector2f(pos_x, pos_y));

    this->impl->display_window.draw(drawtext);
}

std::pair<int, int> GraphicalLibrary::getMousePosition() {
    sf::Vector2i mouse_position = sf::Mouse::getPosition(this->impl->display_window);
    sf::Vector2f worldPos = this->impl->display_window.mapPixelToCoords(mouse_position);
    std::pair<int, int> position;
    position.first = static_cast<int>(worldPos.x);
    position.second = static_cast<int>(worldPos.y);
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

    switch (key) {
        case Key::Space:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
        case Key::Escape:
        case 36:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape);
        case Key::Enter:
        case 58:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter);
        case Key::Backspace:
        case 59:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Backspace);
        case Key::Up:
        case 126:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
        case Key::Left:
        case 123:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
        case Key::Down:
        case 125:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
        case Key::Right:
        case 124:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
        case Key::LShift:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift);
        case Key::RShift:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
        case Key::Tab:
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Tab);
        default:
            return false;
    }
}

bool GraphicalLibrary::isOpen() const { return this->impl->display_window.isOpen(); }

void GraphicalLibrary::pollEvents() {
    while (auto event = this->impl->display_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            this->impl->display_window.close();
        }
        if (event->is<sf::Event::Resized>()) {
            this->impl->display_window.setView(this->impl->view);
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

void GraphicalLibrary::drawBackground(const std::string &texturePath, float pos_x, float pos_y,
                                      int width, int height) {
    auto &cache = this->impl->textureCache;

    if (cache.find(texturePath) == cache.end()) {
        sf::Texture tex;
        if (!tex.loadFromFile(texturePath)) {
            std::cerr << "Failed to load background texture: " << texturePath << std::endl;
            return;
        }
        cache[texturePath] = std::move(tex);
    }

    sf::Texture &tex = cache[texturePath];
    sf::Sprite sprite(tex);
    sprite.setPosition(sf::Vector2f(pos_x, pos_y));

    // Apply colorblind filter
    auto mode = GameSettings::getInstance().getColorblindMode();
    if (mode != ColorblindMode::NONE) {
        int r = 255, g = 255, b = 255;
        GameSettings::getInstance().adjustColor(r, g, b);
        sprite.setColor(sf::Color(r, g, b));
    }

    sf::Vector2u winSize = this->impl->display_window.getSize();
    sf::Vector2u texSize = tex.getSize();

    float scaleX = static_cast<float>(800) / texSize.x;
    float scaleY = static_cast<float>(600) / texSize.y;
    sprite.setScale(sf::Vector2f(scaleX, scaleY));

    this->impl->display_window.draw(sprite);
}

std::pair<int, int> GraphicalLibrary::getWindowSize() {
    sf::Vector2u size = this->impl->display_window.getSize();
    return {static_cast<int>(size.x), static_cast<int>(size.y)};
}

void GraphicalLibrary::drawRectangle(float x, float y, float width, float height, int r, int g,
                                     int b, int a) {
    sf::RectangleShape rect(sf::Vector2f(width, height));
    rect.setPosition(sf::Vector2f(x, y));
    rect.setFillColor(sf::Color(r, g, b, a));
    this->impl->display_window.draw(rect);
}

} // namespace graphical_rtype