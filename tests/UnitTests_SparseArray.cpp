#include <gtest/gtest.h>
#include <string>
#include "../Ecs/includes/SparseArray.hpp" // Ajuste le chemin selon ton dossier

// Un composant simple pour les tests
struct Component {
    int id;
    std::string name;
    
    // Constructeur pour tester emplace_at
    Component(int i, std::string n) : id(i), name(std::move(n)) {}
    
    // Opérateur == pour faciliter les assertions
    bool operator==(const Component& other) const {
        return id == other.id && name == other.name;
    }
};

// 1. Test de l'extension automatique (Auto-resize)
// C'est une feature clé de ton operator[]
TEST(SparseArrayTest, AutoResizeOnAccess) {
    SparseArray<int> array;
    
    // Le tableau est vide
    ASSERT_EQ(array.size(), 0);

    // On accède à l'index 5. Le tableau doit grandir jusqu'à 6 (0 à 5).
    // Note: operator[] renvoie une référence vers l'optional
    array[5] = 42;

    EXPECT_GE(array.size(), 6);
    EXPECT_TRUE(array[5].has_value());
    EXPECT_EQ(array[5].value(), 42);
    
    // Les index avant doivent être vides (std::nullopt)
    EXPECT_FALSE(array[0].has_value());
    EXPECT_FALSE(array[4].has_value());
}

// 2. Test de la version Const (Doit throw et NON resize)
TEST(SparseArrayTest, ConstAccessThrowsOutOfBounds) {
    SparseArray<int> array;
    array[2] = 10; // Resize auto à 3
    
    // On crée une référence const pour forcer l'appel à operator[] const
    const auto& constArray = array;

    // Accès valide
    EXPECT_EQ(constArray[2].value(), 10);

    // Accès invalide (doit throw, pas resize)
    EXPECT_THROW(constArray[10], std::out_of_range);
}

// 3. Test de insert_at (Copie et Move)
TEST(SparseArrayTest, InsertAt) {
    SparseArray<Component> array;
    Component c1(1, "Player");

    // Test Copy
    array.insert_at(2, c1);
    ASSERT_TRUE(array[2].has_value());
    EXPECT_EQ(array[2]->name, "Player");

    // Test Move (c1 est copié, donc on peut créer un temporaire)
    array.insert_at(10, Component(2, "Enemy"));
    EXPECT_EQ(array[10]->name, "Enemy");
    EXPECT_GT(array.size(), 10);
}

// 4. Test de emplace_at (Construction sur place)
TEST(SparseArrayTest, EmplaceAt) {
    SparseArray<Component> array;

    // On passe les arguments du constructeur de Component (int, string)
    array.emplace_at(5, 99, "Boss");

    ASSERT_TRUE(array[5].has_value());
    EXPECT_EQ(array[5]->id, 99);
    EXPECT_EQ(array[5]->name, "Boss");
}

// 5. Test de erase (Suppression logicielle)
TEST(SparseArrayTest, EraseComponent) {
    SparseArray<int> array;
    array[3] = 100;

    ASSERT_TRUE(array[3].has_value());

    array.erase(3);

    // La taille ne doit pas changer (Sparse Array), mais la valeur est reset
    EXPECT_FALSE(array[3].has_value());
    EXPECT_GE(array.size(), 4); // Taille min pour index 3
}

// 6. Test de get_index (Pointer arithmetic)
// C'est une méthode délicate qui utilise l'arithmétique de pointeurs
TEST(SparseArrayTest, GetIndex) {
    SparseArray<int> array;
    array[5] = 50;
    array[10] = 100;

    // Récupère une référence vers l'élément interne
    auto& refVal5 = array[5];
    auto& refVal10 = array[10];

    EXPECT_EQ(array.get_index(refVal5), 5);
    EXPECT_EQ(array.get_index(refVal10), 10);

    // Test avec une variable externe (ne fait pas partie du tableau)
    std::optional<int> externalVal = 50;
    EXPECT_THROW(array.get_index(externalVal), std::runtime_error);
}

// 7. Test des itérateurs (Basique)
TEST(SparseArrayTest, Iterators) {
    SparseArray<int> array;
    array[0] = 1;
    array[1] = 2;
    array[2] = 3;

    int count = 0;
    for (const auto& opt : array) {
        if (opt.has_value()) {
            count++;
        }
    }
    EXPECT_EQ(count, 3);
}