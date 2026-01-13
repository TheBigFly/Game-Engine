#include <gtest/gtest.h>
#include "../Client/Generate_Drawable.hpp"
#include "../Ecs/Components/Comp_Drawable.hpp"

using namespace ecs::component;

TEST(GenerateDrawableTest, GeneratePlayers) {
    Generate_Drawable gen;

    Drawable p1 = gen.Generate_Player1();
    EXPECT_EQ(p1.texturePath, "Client/Assets/sprites/PlayerSpaceships.gif");
    EXPECT_EQ(p1.width, 32);
    EXPECT_EQ(p1.height, 16);
    EXPECT_FLOAT_EQ(p1.scale, 0.05f);

    Drawable p2 = gen.Generate_Player2();
    EXPECT_EQ(p2.left_corner_height, 20); 
}

TEST(GenerateDrawableTest, GenerateEnemies) {
    Generate_Drawable gen;

    Drawable fast = gen.Generate_FastEnnemy();
    EXPECT_EQ(fast.texturePath, "Client/Assets/sprites/Ennemy_Fast.gif");
    EXPECT_EQ(fast.nb_sprites, 8); 

    Drawable boss = gen.Generate_BossEnnemy();
    EXPECT_EQ(boss.texturePath, "Client/Assets/sprites/Ennemy_Boss.gif");
    EXPECT_FLOAT_EQ(boss.scale, 0.2f);
}

TEST(GenerateDrawableTest, GenerateProjectiles) {
    Generate_Drawable gen;

    Drawable bullet = gen.Generate_Bullet();
    EXPECT_EQ(bullet.texturePath, "Client/Assets/sprites/bullet.gif");
    EXPECT_EQ(bullet.width, 14);

    Drawable lazer = gen.Generate_Lazer();
    EXPECT_EQ(lazer.texturePath, "Client/Assets/sprites/Lazer.gif");
    EXPECT_EQ(lazer.width, 50);
}

TEST(GenerateDrawableTest, GenerateOthers) {
    Generate_Drawable gen;
    
    auto tank = gen.Generate_TankEnnemy();
    EXPECT_EQ(tank.rect_width, 30);
    
    auto shoot = gen.Generate_ShootEnnemy();
    EXPECT_EQ(shoot.rect_height, 28);
    
    auto basic = gen.Generate_BasicEnnemy();
    EXPECT_EQ(basic.layer, 5);
}