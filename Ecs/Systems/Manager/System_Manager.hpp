#ifndef SYSTEM_MANAGER_HPP
#define SYSTEM_MANAGER_HPP

#include <vector>
#include <memory>
#include <cstddef>
#include "../ISystem.hpp"

// Forward declaration
class Registry;

class System_Manager {
    private:
        std::vector<std::shared_ptr<ISystem>> _system_manager;

    public:
        System_Manager();
        ~System_Manager();

        size_t add_system(std::shared_ptr<ISystem> system);
        void run(Registry &registry);
};

#endif