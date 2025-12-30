#include <gtest/gtest.h>

// Inclus les headers de tes bibliothèques ici
// Assure-toi que les chemins d'include sont accessibles
// Tu devras peut-être ajouter target_include_directories dans le CMake des tests
#include "../Ecs/Registry/Registry.hpp" 
// #include "../Network/Packet.hpp"

// --- TEST ECS ---
TEST(ECSTest, SpawnEntityIncrementsCount) {
    // Remplace par ta vraie classe Registry
    // Registry reg;
    // auto e = reg.spawnEntity();
    // EXPECT_EQ(e, 0); 
    EXPECT_EQ(1, 1); // Placeholder pour vérifier que GTest fonctionne
}

// --- TEST PROTOCOLE ---
TEST(ProtocolTest, MagicNumberCheck) {
    // Si tu as une constante pour identifier tes paquets
    int magic = 0xDEADBEEF; 
    EXPECT_EQ(magic, 0xDEADBEEF);
}

// Pas besoin de main(), GTest::gtest_main s'en charge !