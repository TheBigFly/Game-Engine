#include "Sys_Death.hpp"
#include "../Registry/Registry.hpp"
#include "../Components/Comp_Health.hpp"
#include "../Components/Comp_Destructible.hpp"

namespace ecs {
    namespace system {
        void Death::tick_run(Registry &registry) {
            auto &healths = registry.get_components<ecs::component::Health>();
            auto &destructibles = registry.get_components<ecs::component::Destructible>();
            const auto &entities = registry.get_entity_manager().entity_get_all();

            for (size_t entity : entities) {
                if (entity >= healths.size() || !healths[entity].has_value())
                    continue;
                if (entity >= destructibles.size() || !destructibles[entity].has_value())
                    continue;

                if (healths[entity]->current <= 0) {
                    destructibles[entity]->isAlive = false;
                }
            }
        }
    }
}