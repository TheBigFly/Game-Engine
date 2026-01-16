/*
** EPITECH PROJECT, 2025
** Bomberman Server
** File description:
** Sys_PowerupCollection - Handle powerup collection by players
*/

#ifndef SYS_POWERUP_COLLECTION_HPP_
#define SYS_POWERUP_COLLECTION_HPP_

#include "../../../Lib/Ecs/Systems/ISystem.hpp"
#include "ServerContext.hpp"

namespace bomberman {
namespace system {

class PowerupCollection : public ISystem {
  public:
    explicit PowerupCollection(ServerContext &context);
    ~PowerupCollection() = default;

    void tick_run(Registry &registry) override;

  private:
    ServerContext &_context;
};

} // namespace system
} // namespace bomberman

#endif /* !SYS_POWERUP_COLLECTION_HPP_ */
