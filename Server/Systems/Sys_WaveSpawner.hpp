#ifndef SYS_WAVE_SPAWNER_HPP
#define SYS_WAVE_SPAWNER_HPP

#include "../Lib/Ecs/Systems/ISystem.hpp"
#include "../../Network/Protocol/PayloadTypes.hpp"
#include "../Game/WaveManager.hpp"
#include "ServerContext.hpp"

namespace rtype {
namespace system {

class WaveSpawner : public ISystem {
  public:
    WaveSpawner() = default;
    ~WaveSpawner() = default;

    void tick_run(Registry &registry) override;

    void setContext(ServerContext *ctx) { _context = ctx; }
    void setWaveManager(WaveManager *waveManager) { _waveManager = waveManager; }

  private:
    int32_t getHealthForType(network::payload::EntityType type);
    float getSpeedForType(network::payload::EntityType type);

    ServerContext *_context = nullptr;
    WaveManager *_waveManager = nullptr;
};

} // namespace system
} // namespace rtype

#endif
