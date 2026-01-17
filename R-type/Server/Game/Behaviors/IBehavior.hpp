/*
** EPITECH PROJECT, 2025
** RType
** File description:
** IBehavior - Interface for entity behaviors
*/

#ifndef IBEHAVIOR_HPP
#define IBEHAVIOR_HPP

#include <cstddef>
#include <cstdint>
#include <functional>

class Registry;

namespace rtype {
namespace behavior {

using ShootCallback = std::function<void(uint32_t entityNetId, float x, float y)>;
using ShootHeavyCallback = std::function<void(uint32_t entityNetId, float x, float y)>;
using PlayerShootCallback = std::function<void(uint32_t ownerNetId, float x, float y)>;

struct BehaviorContext {
    float deltaTime = 0.0f;
    ShootCallback shootCallback = nullptr;
    ShootHeavyCallback shootHeavyCallback = nullptr;
    PlayerShootCallback playerShootCallback = nullptr;
};

class IBehavior {
  public:
    virtual ~IBehavior() = default;

    virtual void update(Registry &registry, size_t entity, uint32_t netId,
                        const BehaviorContext &ctx) = 0;

    virtual const char *getName() const = 0;
};

} // namespace behavior
} // namespace rtype

#endif // IBEHAVIOR_HPP
