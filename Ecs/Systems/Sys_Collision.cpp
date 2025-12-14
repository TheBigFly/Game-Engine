#include "Sys_Collision.hpp"
#include "../Components/Comp_Position.hpp"
#include "../Components/Comp_Collision.hpp"
#include "../Components/Comp_Destructible.hpp"

namespace ecs {
    namespace system {

        bool Collision::checkAABB(
            float x1, float y1, float w1, float h1, float ox1, float oy1,
            float x2, float y2, float w2, float h2, float ox2, float oy2
        ) {
            float left1 = x1 + ox1;
            float right1 = left1 + w1;
            float top1 = y1 + oy1;
            float bottom1 = top1 + h1;

            float left2 = x2 + ox2;
            float right2 = left2 + w2;
            float top2 = y2 + oy2;
            float bottom2 = top2 + h2;

            return !(right1 < left2 || right2 < left1 || bottom1 < top2 || bottom2 < top1);
        }

        void Collision::handleCollision(Registry &registry, size_t e1, size_t e2) {
            auto &destructibles = registry.get_components<component::Destructible>();

            if (e1 < destructibles.size() && destructibles[e1].has_value()) {
                destructibles[e1].value().isAlive= false;
            }
            if (e2 < destructibles.size() && destructibles[e2].has_value()) {
                destructibles[e2].value().isAlive = false;
            }
        }

        void Collision::tick_run(Registry &registry) {
            auto &positions = registry.get_components<component::Position>();
            auto &collisions = registry.get_components<component::Collision>();
            auto &entities = registry.get_entity_manager().entity_get_all();

            std::vector<size_t> collidables;

            for (size_t entity : entities) {
                if (entity < positions.size() && entity < collisions.size() &&
                    positions[entity].has_value() && collisions[entity].has_value()) {
                    collidables.push_back(entity);
                }
            }

            for (size_t i = 0; i < collidables.size(); ++i) {
                for (size_t j = i + 1; j < collidables.size(); ++j) {
                    size_t e1 = collidables[i];
                    size_t e2 = collidables[j];

                    auto &pos1 = positions[e1].value();
                    auto &col1 = collisions[e1].value();
                    auto &pos2 = positions[e2].value();
                    auto &col2 = collisions[e2].value();

                    if (checkAABB(
                        pos1.x, pos1.y, col1.width, col1.height, col1.offsetX, col1.offsetY,
                        pos2.x, pos2.y, col2.width, col2.height, col2.offsetX, col2.offsetY
                    )) {
                        handleCollision(registry, e1, e2);
                    }
                }
            }
        }
    }
}