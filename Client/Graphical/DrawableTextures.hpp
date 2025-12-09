/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** DrawableTextures
*/

#ifndef DRAWABLETEXTURES_HPP_
#define DRAWABLETEXTURES_HPP_
    #include <SFML/Graphics.hpp>

class DrawableTextures {
    public:
        DrawableTextures(std::string _sprite_path);
        ~DrawableTextures() = default;
        void addTexturePath(std::string sprite_path);
        void generateTexture();
        sf::Texture get_texture();

    protected:
    private:
        std::string sprite_path;
        sf::Texture drawable_texture;

};

#endif /* !DRAWABLETEXTURES_HPP_ */
