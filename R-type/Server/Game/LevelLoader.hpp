#ifndef LEVEL_LOADER_HPP
#define LEVEL_LOADER_HPP

#include "LevelData.hpp"
#include <string>

namespace rtype {

class LevelLoader {
  public:
    static LevelData loadFromFile(const std::string &path);
    static LevelData loadFromJson(const std::string &jsonStr);

    static LevelData getDefaultLevel(uint8_t levelId);

  private:
    static network::payload::EntityType parseEnemyType(const std::string &type);
    static network::payload::EntityType parsePowerupType(const std::string &type);
    static WallPosition parseWallPosition(const std::string &pos);
    static WaveEndCondition parseEndCondition(const std::string &cond);
};

} // namespace rtype

#endif
