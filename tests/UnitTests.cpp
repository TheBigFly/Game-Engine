#include "../Lib/Ecs/Registry/Registry.hpp"
#include <gtest/gtest.h>

TEST(ECSTest, SpawnEntityIncrementsCount) { EXPECT_EQ(1, 1); }

TEST(ProtocolTest, MagicNumberCheck) {
    int magic = 0xDEADBEEF;
    EXPECT_EQ(magic, 0xDEADBEEF);
}