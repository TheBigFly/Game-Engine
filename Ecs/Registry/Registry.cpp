#include "Registry.hpp"

Registry::Registry()
{
}

Entity_Manager &Registry::get_entity_manager()
{
    return _entity_manager;
}

System_Manager &Registry::get_system_manager()
{
    return _system_manager;
}

size_t Registry::spawn_entity()
{
    size_t new_id = _entity_manager.entity_new(*this);

    for (auto &add_func : _entity_add_functions) {
        add_func(*this, new_id);
    }
    return new_id;
}

void Registry::kill_entity(size_t entity)
{
    for (auto &kill_func : _entity_kill_functions) {
        kill_func(*this, entity);
    }
    _entity_manager.kill_it(*this, entity);
}
