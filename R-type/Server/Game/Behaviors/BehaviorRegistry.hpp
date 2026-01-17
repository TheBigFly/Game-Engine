/*
** EPITECH PROJECT, 2025
** RType
** File description:
** BehaviorRegistry - Manages all entity behaviors
*/

#ifndef BEHAVIOR_REGISTRY_HPP
#define BEHAVIOR_REGISTRY_HPP

#include "IBehavior.hpp"
#include <memory>
#include <string>
#include <unordered_map>

namespace rtype {
namespace behavior {

class BehaviorRegistry {
  public:
    static BehaviorRegistry &getInstance() {
        static BehaviorRegistry instance;
        return instance;
    }

    void registerBehavior(const std::string &name, std::unique_ptr<IBehavior> behavior) {
        _behaviors[name] = std::move(behavior);
    }

    IBehavior *getBehavior(const std::string &name) {
        auto it = _behaviors.find(name);
        if (it != _behaviors.end()) {
            return it->second.get();
        }
        return nullptr;
    }

    bool hasBehavior(const std::string &name) const {
        return _behaviors.find(name) != _behaviors.end();
    }

    void initializeDefaultBehaviors();

  private:
    BehaviorRegistry() = default;

    std::unordered_map<std::string, std::unique_ptr<IBehavior>> _behaviors;
};

} // namespace behavior
} // namespace rtype

#endif // BEHAVIOR_REGISTRY_HPP
