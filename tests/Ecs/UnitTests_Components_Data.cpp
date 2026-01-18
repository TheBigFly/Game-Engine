#include <gtest/gtest.h>
#include "../../Lib/Ecs/Components/Comp_Damage.hpp"
#include "../../Lib/Ecs/Components/Comp_DeltaTime.hpp"
#include "../../Lib/Ecs/Components/Comp_Owner.hpp"

TEST(ComponentTest, Damage_DefaultConstructor) {
    ecs::component::Damage dmg;
    EXPECT_EQ(dmg.amount, 10);
}

TEST(ComponentTest, Damage_ParameterizedConstructor) {
    ecs::component::Damage dmg(50);
    EXPECT_EQ(dmg.amount, 50);
    
    ecs::component::Damage heal(-20);
    EXPECT_EQ(heal.amount, -20);
}

TEST(ComponentTest, DeltaTime_DefaultConstructor) {
    ecs::component::DeltaTime dt;
    EXPECT_FLOAT_EQ(dt.value, 0.0f);
}

TEST(ComponentTest, DeltaTime_ParameterizedConstructor) {
    ecs::component::DeltaTime dt(0.016f);
    EXPECT_FLOAT_EQ(dt.value, 0.016f);
}

TEST(ComponentTest, DeltaTime_Modification) {
    ecs::component::DeltaTime dt;
    dt.value = 1.5f;
    EXPECT_FLOAT_EQ(dt.value, 1.5f);
}

TEST(ComponentTest, Owner_DefaultConstructor) {
    ecs::component::Owner owner;
    EXPECT_EQ(owner.networkId, 0);
}

TEST(ComponentTest, Owner_ParameterizedConstructor) {
    uint32_t expectedId = 12345;
    ecs::component::Owner owner(expectedId);
    EXPECT_EQ(owner.networkId, expectedId);
}

TEST(ComponentTest, Owner_Assignment) {
    ecs::component::Owner owner(10);
    owner.networkId = 999;
    EXPECT_EQ(owner.networkId, 999);
}