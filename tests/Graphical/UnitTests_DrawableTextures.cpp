#include <gtest/gtest.h>
#include <string>
#include "../../Lib/Graphical/DrawableTextures.hpp"

TEST(DrawableTexturesTest, ConstructorHandlesMissingFile) {
    DrawableTextures dt("chemin/inexistant/sprite.png");
    const sf::Texture& tex = dt.get_texture();
    EXPECT_EQ(tex.getSize().x, 0);
}

TEST(DrawableTexturesTest, AddPathAndGenerate) {
    DrawableTextures dt("init.png");
        dt.addTexturePath("nouveau_chemin.png");
    dt.generateTexture();
    
    SUCCEED();
}