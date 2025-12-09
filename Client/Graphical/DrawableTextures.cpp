/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** DrawableTextures
*/

#include "DrawableTextures.hpp"

DrawableTextures::DrawableTextures(std::string _sprite_path)
{
    this->sprite_path = _sprite_path;
    this->drawable_texture.loadFromFile(this->sprite_path);
}

DrawableTextures::~DrawableTextures()
{
}

void DrawableTextures::addTexturePath(std::string sprite_path)
{
    this->sprite_path = sprite_path;
}

void DrawableTextures::generateTexture()
{
    this->drawable_texture.loadFromFile(this->sprite_path);
}

sf::Texture DrawableTextures::get_texture()
{
    return this->drawable_texture;
}