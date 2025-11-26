#include <cstddef>
#include <vector>


class Registry; // Forward declaration  

class Entity_Manager {
private:
    std::vector<size_t> _entity;
    std::vector<size_t> _dead_entity;
    size_t _entity_array_size;
    size_t _future_entity_size;

public:
    Entity_Manager(size_t default_size);
    ~Entity_Manager();

    size_t entity_new(Registry &registry);

    void kill_it(Registry &registry, size_t entity);
    bool does_it_exist(size_t entity);
    size_t number_of_entities(void);
    const std::vector<size_t> &entity_get_all(void) const;
};
