#ifndef ENTITY_MANAGER_HPP
#define ENTITY_MANAGER_HPP

#include <cstddef>
#include <vector>


class Registry; // Forward declaration  

class Entity_Manager {
private:
    std::vector<size_t> _entity;
    std::vector<size_t> _dead_entity;
    size_t _next_entity_value;

public:
    Entity_Manager();
    ~Entity_Manager();

    size_t entity_new(Registry &registry);
    void kill_it(Registry &registry, const size_t entity);
    bool does_it_exist(const size_t entity);
    size_t number_of_entities(void);
    const std::vector<size_t> &entity_get_all(void) const;
};

#endif
