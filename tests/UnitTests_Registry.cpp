#include <gtest/gtest.h>
#include "../Ecs/Registry/Registry.hpp" // Ajuste le chemin selon ta structure

// --- COMPOSANTS DUMMY POUR LES TESTS ---
// On utilise des structs simples pour vérifier que les données sont bien stockées
struct Position {
    float x, y;
};

struct Velocity {
    float vx, vy;
};

struct Health {
    int hp;
};

// --- TESTS ---

// 1. Test basique de l'enregistrement
TEST(RegistryTest, RegisterComponent) {
    Registry registry;

    // Au début, ça doit throw car non enregistré
    EXPECT_THROW(registry.get_components<Position>(), std::runtime_error);

    // On enregistre
    registry.register_component<Position>();

    // Maintenant ça ne doit plus throw
    EXPECT_NO_THROW(registry.get_components<Position>());
}

// 2. Test d'ajout et de récupération de données
TEST(RegistryTest, AddAndRetrieveComponent) {
    Registry registry;
    registry.register_component<Position>();

    size_t entity = registry.spawn_entity();

    // Ajout du composant
    registry.add_component<Position>(entity, Position{10.5f, 20.0f});

    // Récupération via le SparseArray
    auto& positions = registry.get_components<Position>();
    
    // NOTE: J'assume ici que ton SparseArray a un opérateur [] 
    // qui retourne une std::optional ou un objet vérifiable.
    // Adapte la ligne ci-dessous selon ton SparseArray.hpp :
    ASSERT_TRUE(positions[entity].has_value()); 
    
    EXPECT_FLOAT_EQ(positions[entity]->x, 10.5f);
    EXPECT_FLOAT_EQ(positions[entity]->y, 20.0f);
}

// 3. Test CRITIQUE : Suppression automatique (La lambda dans register_component)
TEST(RegistryTest, KillEntityRemovesComponents) {
    Registry registry;
    registry.register_component<Health>();
    
    size_t entity = registry.spawn_entity();
    
    // On donne de la vie à l'entité
    registry.add_component(entity, Health{100});
    
    // Vérification pré-suppression
    ASSERT_TRUE(registry.get_components<Health>()[entity].has_value());

    // ACTION : On tue l'entité
    registry.kill_entity(entity);

    // VERIFICATION : Le composant Health doit avoir été retiré du SparseArray
    // grâce à la lambda stockée dans _entity_kill_functions
    auto& healths = registry.get_components<Health>();
    EXPECT_FALSE(healths[entity].has_value());
}

// 4. Test de gestion de plusieurs composants
TEST(RegistryTest, MultipleComponentsManagement) {
    Registry registry;
    registry.register_component<Position>();
    registry.register_component<Velocity>();

    size_t entity = registry.spawn_entity();

    registry.add_component(entity, Position{0, 0});
    registry.add_component(entity, Velocity{1, 1});

    // Vérifie que les deux existent
    EXPECT_TRUE(registry.get_components<Position>()[entity].has_value());
    EXPECT_TRUE(registry.get_components<Velocity>()[entity].has_value());

    // Vérifie qu'on ne supprime qu'un seul composant manuellement
    registry.remove_component<Velocity>(entity);

    EXPECT_TRUE(registry.get_components<Position>()[entity].has_value()); // Toujours là
    EXPECT_FALSE(registry.get_components<Velocity>()[entity].has_value()); // Parti
}

// 5. Test de réutilisation d'ID (Si ton EntityManager le gère)
TEST(RegistryTest, EntityIDRecycling) {
    Registry registry;
    registry.register_component<Position>();

    size_t e1 = registry.spawn_entity();
    registry.add_component(e1, Position{10, 10});
    
    registry.kill_entity(e1); // e1 est mort, ses composants nettoyés

    size_t e2 = registry.spawn_entity(); 
    // Selon ton implémentation, e2 pourrait être égal à e1 (recyclage)
    // ou simplement un nouvel ID.
    
    // Quoi qu'il arrive, la nouvelle entité ne doit PAS avoir les vieux composants
    auto& positions = registry.get_components<Position>();
    
    if (positions.size() > e2) { // Si le tableau est assez grand
         // Si ton SparseArray retourne un optional vide par défaut
         EXPECT_FALSE(positions[e2].has_value()); 
    }
}