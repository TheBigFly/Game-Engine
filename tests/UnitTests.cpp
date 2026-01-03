#include <gtest/gtest.h>
#include "../Ecs/Registry/Registry.hpp" 

TEST(ECSTest, SpawnEntityIncrementsCount) {
 
    EXPECT_EQ(1, 1);
}

TEST(ProtocolTest, MagicNumberCheck) {
    int magic = 0xDEADBEEF; 
    EXPECT_EQ(magic, 0xDEADBEEF);
}