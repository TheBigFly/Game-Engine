/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** GraphicalLibrary
*/

#ifndef GRAPHICALLIBRARY_HPP_
#define GRAPHICALLIBRARY_HPP_

#include <iostream>
#include <memory>
#include <utility>

// #include "DrawableTextures.hpp"
#include "IGraphicalLIbrary.hpp"

namespace graphical_rtype {

namespace Key {
constexpr int Escape = 256;
constexpr int Enter = 257;
constexpr int Space = ' ';
constexpr int Backspace = 259;
constexpr int Up = 260;
constexpr int Down = 261;
constexpr int Left = 262;
constexpr int Right = 263;
constexpr int LShift = 264;
constexpr int RShift = 265;
constexpr int Tab = 258;
} // namespace Key

class GraphicalLibrary : public IGraphicalLIbrary {
  public:
    GraphicalLibrary();
    ~GraphicalLibrary();

    void createWindow(int width, int height, std::string title) override;
    void display_game_window() override;
    void clearWindow() override;
    // void drawSprite(DrawableTextures texture, float pos_x, float pos_y) override;
    void drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height,
                    int rect_height, int rect_width, int left_corner_widht, int left_corner_height,
                    float scale, int nb_sprites, int current_sprite, float text_scale) override;
    void drawText(std::string text, float pos_x, float pos_y, float scale, int r = 255, int g = 255,
                  int b = 255) override;
    std::pair<int, int> getMousePosition() override;
    bool isBeingPressed(int key) override;
    bool isOpen() const override;
    void pollEvents() override;
    bool isMouseButtonPressed(int button) override;
    void closeWindow() override;
    void drawBackground(const std::string &texturePath, float pos_x, float pos_y, int width,
                        int height) override;
    void playShoot() override;
    void playBomb() override;
    void play_music(std::string path) override;
    void stop_music() override;
    void soundUpdate() override;
    void playKey() override;
    std::pair<int, int> getWindowSize() override;
    void drawRectangle(float x, float y, float width, float height, int r, int g, int b,
                       int a = 255) override;

  protected:
  private:
    struct Graphical_Impl;
    std::unique_ptr<Graphical_Impl> impl;
};

} // namespace graphical_rtype
#endif