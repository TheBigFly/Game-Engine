#include <algorithm>
#include "Entity_Manager.hpp"


Entity_Manager::Entity_Manager() : _next_entity_value(0) {}

Entity_Manager::~Entity_Manager() {}

size_t Entity_Manager::entity_new(Registry &registry) {
    size_t new_id;

    if (!_dead_entity.empty()) {
        new_id = _dead_entity.back();
        _dead_entity.pop_back();
    } else {
        new_id = _next_entity_value;
        _next_entity_value++;
    }
    _entity.push_back(new_id);
    return new_id;
}

void Entity_Manager::kill_it(Registry &registry, const size_t entity) {
    auto it = std::find(_entity.begin(), _entity.end(), entity);

    if (it != _entity.end()) {
        _dead_entity.push_back(entity);
        *it = _entity.back();
        _entity.pop_back();
        // still need to set to null the entity's components in registry
    }
}

bool Entity_Manager::does_it_exist(const size_t entity) {
    auto it = std::find(_entity.begin(), _entity.end(), entity);
    
    return it != _entity.end();
}

size_t Entity_Manager::number_of_entities(void) {
    return _entity.size();
}

const std::vector<size_t> &Entity_Manager::entity_get_all(void) const {
    return _entity;
}
