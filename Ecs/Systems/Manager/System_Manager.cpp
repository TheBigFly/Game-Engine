#include "System_Manager.hpp"


System_Manager::System_Manager() {
}

System_Manager::~System_Manager() {
    _system_manager.clear();
}

size_t System_Manager::add_system(std::shared_ptr<ISystem> system) {
    _system_manager.push_back(system);
    return _system_manager.size() - 1;
}

void System_Manager::run(Registry &registry) {
    for (auto &system : _system_manager) {
        if (system) {
            system->tick_run(registry);
        }
    }
}
