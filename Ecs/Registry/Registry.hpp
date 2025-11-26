#include <unordered_map>
#include <any>
#include <cstddef>       
#include <vector>

// see that later
#include "EntityManager.hpp"
#include "SystemManager.hpp"


class Registry {
private:
    Entity_Manager _entity_manager;
    System_Manager _system_manager;
    std::unordered_map<int/* enum or other for later*/, SparseArray<std::any>> _component_map;

public:
    Registry();
    ~Registry();

    Entity_Manager &get_entity_manager();
    System_Manager &get_system_manager();
    std::unordered_map<int, SparseArray<std::any>> &get_component_map();
};