#include "../../R-type/Client/Generate_Drawable.hpp"
#include <gtest/gtest.h>

TEST(GenerateDrawableTest, GenerateAssets) {
    ecs::component::Generate_Drawable generator;

    auto p1 = generator.Generate_Player1();
    EXPECT_EQ(p1.texturePath, "R-type/Client/Assets/sprites/PlayerSpaceships.gif");

    auto fast = generator.Generate_FastEnnemy();
    EXPECT_EQ(fast.texturePath, "R-type/Client/Assets/sprites/Ennemy_Fast.gif");

    auto lazer = generator.Generate_Lazer();
    EXPECT_EQ(lazer.texturePath, "R-type/Client/Assets/sprites/Lazer.gif");
}

TEST(GenerateDrawableTest, GenerateWall) {
    ecs::component::Generate_Drawable generator;

    auto wall = generator.Generate_Wall();
    EXPECT_EQ(wall.texturePath, "R-type/Client/Assets/sprites/world_borders.png");
    EXPECT_EQ(wall.scale, -1.0f);
}