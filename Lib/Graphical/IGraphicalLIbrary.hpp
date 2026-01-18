/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** IGraphicalLIbrary
*/

#ifndef IGRAPHICALLIBRARY_HPP_
#define IGRAPHICALLIBRARY_HPP_

// #include "DrawableTextures.hpp"

namespace graphical_rtype {

#include <iostream>

class IGraphicalLIbrary {
  public:
    virtual ~IGraphicalLIbrary() {}
    virtual void createWindow(int height, int width, std::string title) = 0;
    virtual void display_game_window() = 0;
    virtual void clearWindow() = 0;
    // virtual void drawSprite(DrawableTextures texture, float pos_x, float pos_y) = 0;
    virtual void drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height,
                            int rect_height, int rect_width, int left_corner_widht,
                            int left_corner_height, float scale, int nb_sprites, int current_sprite,
                            float text_scale) = 0;
    virtual std::pair<int, int> getMousePosition() = 0;
    virtual bool isBeingPressed(int key) = 0;
    virtual void drawText(std::string text, float pos_x, float pos_y, float scale, int r = 255,
                          int g = 255, int b = 255) = 0;
    virtual bool isOpen() const = 0;
    virtual void pollEvents() = 0;
    virtual bool isMouseButtonPressed(int button) = 0;
    virtual void closeWindow() = 0;
    virtual void drawBackground(const std::string &texturePath, float pos_x, float pos_y, int width,
                                int height) = 0;
    virtual void playShoot() = 0;
    virtual void playBomb() = 0;
    virtual void play_music(std::string path) = 0;
    virtual void stop_music() = 0;
    virtual void soundUpdate() = 0;
    virtual void playKey() = 0;
    virtual void drawRectangle(float x, float y, float width, float height, int r, int g, int b,
                               int a = 255) = 0;
    virtual std::pair<int, int> getWindowSize() = 0;

  protected:
  private:
};

} // namespace graphical_rtype

#endif /* !IGRAPHICALLIBRARY_HPP_ */