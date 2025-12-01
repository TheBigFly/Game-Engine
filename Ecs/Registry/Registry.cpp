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
