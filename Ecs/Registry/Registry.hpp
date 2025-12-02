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
        
        std::vector<std::function<void(Registry &, size_t)>> _entity_add_functions;

    public:
        Registry();
        ~Registry() = default;

        template <class Component>
        SparceArray<Component> &register_component() {
            std::type_index index(typeid(Component));

            _components_arrays[index] = SparceArray<Component>();

            _entity_kill_functions.push_back([this](Registry &, size_t entity) {
                auto &array = this->get_components<Component>();
                array.erase(entity);
            });

            _entity_add_functions.push_back([this](Registry &, size_t entity) {
                auto &array = this->get_components<Component>();
                (void)array[entity]; 
            });

            return std::any_cast<SparceArray<Component> &>(_components_arrays[index]);
        }

        template <class Component>
        SparceArray<Component> &get_components() {
            std::type_index index(typeid(Component));

            if (_components_arrays.find(index) == _components_arrays.end()) {
                throw std::runtime_error("Component not registered");
            }
            return std::any_cast<SparceArray<Component> &>(_components_arrays[index]);
        }

        template <typename Component>
        typename SparceArray<Component>::reference_type add_component(size_t to, Component &&c) {
            return get_components<Component>().insert_at(to, std::forward<Component>(c));
        }

        template <typename Component>
        void remove_component(size_t from) {
            get_components<Component>().erase(from);
        }

        size_t spawn_entity();
        void kill_entity(size_t entity);

        Entity_Manager &get_entity_manager();
        System_Manager &get_system_manager();
};

#endif /* !REGISTRY_HPP */
