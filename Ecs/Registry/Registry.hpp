#ifndef REGISTRY_HPP
#define REGISTRY_HPP

#include <unordered_map>
#include <typeindex>
#include <any>
#include <functional>
#include <vector>
#include <stdexcept>

#include "Entity_Manager.hpp"
#include "../Systems/Manager/System_Manager.hpp" 
#include "../includes/SparceArray.hpp"

class Registry {
    private:
        Entity_Manager _entity_manager;
        System_Manager _system_manager;

        std::unordered_map<std::type_index, std::any> _components_arrays;

        std::vector<std::function<void(Registry &, size_t)>> _entity_kill_functions;

    public:
        Registry();
        ~Registry() = default;


        size_t spawn_entity();
        void kill_entity(size_t entity);

        Entity_Manager &get_entity_manager();
        System_Manager &get_system_manager();
};

#endif /* !REGISTRY_HPP */