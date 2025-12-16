/*
** EPITECH PROJECT, 2025
** R-TYPE
** File description:
** DrawableTextures
*/

#include "DrawableTextures.hpp"
#include <iostream>
#include <string>

DrawableTextures::DrawableTextures(std::string _sprite_path) {
    this->sprite_path = _sprite_path;

    if (!this->drawable_texture.loadFromFile(this->sprite_path)) {
        std::cerr << "Erreur: Impossible de charger la texture dans le constructeur : "
                  << this->sprite_path << std::endl;
    }
}

void DrawableTextures::addTexturePath(std::string sprite_path) {
    this->sprite_path = sprite_path;
}

void DrawableTextures::generateTexture() {
    if (!this->drawable_texture.loadFromFile(this->sprite_path)) {
        std::cerr << "Erreur de chargement lors de generateTexture pour: " << this->sprite_path
                  << std::endl;
    }
}

const sf::Texture &DrawableTextures::get_texture() const {
    return this->drawable_texture;
}