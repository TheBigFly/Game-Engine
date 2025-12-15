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
#include "IGraphicalLIbrary.hpp"
#include "DrawableTextures.hpp"

namespace graphical_rtype {

class GraphicalLibrary : public IGraphicalLIbrary{
    public:
        GraphicalLibrary();
        ~GraphicalLibrary(); 
        
        void createWindow(int width, int height, std::string title) override;
        void display_game_window() override;
        void clearWindow() override;
        void drawSprite(DrawableTextures texture, float pos_x, float pos_y) override;
        void drawSprite(std::string sprite, float pos_x, float pos_y, int width, int height, int rect_height, int rect_width, int left_corner_widht, int left_corner_height, float scale) override;
        void drawText(std::string text, float pos_x, float pos_y, float scale) override;
        std::pair<int , int> getMousePosition() override;
        bool isBeingPressed(int key) override;
        bool isOpen() const override;
        void pollEvents() override;
        bool isMouseButtonPressed(int button) override;
        void closeWindow() override;
        
    protected:
    private:
        struct Graphical_Impl;
        std::unique_ptr<Graphical_Impl> impl;
};

}
#endif