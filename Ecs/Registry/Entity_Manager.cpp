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
