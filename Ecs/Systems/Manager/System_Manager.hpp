#include <cstddef>
#include <vector>
#include "ISystem.hpp"


class Registry; // Forward declaration

class System_Manager {
private:
    std::vector<ISystem> _system_manager; 

public:
    System_Manager();
    ~System_Manager();

    size_t new_system(Registry &registry, ISystem system);
    void run(Registry &registry);
};