#ifndef ENTITY_MANAGER_HPP
#define ENTITY_MANAGER_HPP

#include <cstddef>
#include <unordered_set>
#include <vector>

class Registry;

class Entity_Manager {
  private:
    std::unordered_set<size_t> _entity;
    std::vector<size_t> _dead_entity;
    size_t _next_entity_value;

  public:
    Entity_Manager();
    ~Entity_Manager();

    size_t entity_new(void);
    void kill_it(const size_t entity);
    bool does_it_exist(const size_t entity);
    size_t number_of_entities(void);

    const std::unordered_set<size_t> &entity_get_all(void) const;
};

#endif