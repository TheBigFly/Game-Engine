#include "Sys_Destruction.hpp"
#include "../Registry/Registry.hpp"
#include "../Components/Comp_Destructible.hpp"
#include <vector>

namespace ecs {
    namespace system {
        void Destruction::tick_run(Registry &registry) {
            auto &destructibles = registry.get_components<ecs::component::Destructible>();
            const auto &entities = registry.get_entity_manager().entity_get_all();

            std::vector<size_t> to_kill;

            for (size_t entity : entities) {
                if (entity < destructibles.size() && destructibles[entity].has_value()) {
                    if (!destructibles[entity]->isAlive) {
                        to_kill.push_back(entity);
                    }
                }
            }

            for (size_t entity : to_kill) {
                registry.kill_entity(entity);
            }
        }
    }
}