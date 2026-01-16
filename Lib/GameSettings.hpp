/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameSettings - Manages key mappings and accessibility settings
*/

#ifndef GAMESETTINGS_HPP
#define GAMESETTINGS_HPP

#include "../Lib/Graphical/GraphicalLibrary.hpp"
#include <fstream>
#include <string>
#include <unordered_map>

enum class GameAction {
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    ACTION_PRIMARY,  // Shoot (R-Type) or Place Bomb (Bomberman)
    ACTION_SECONDARY
};

enum class ColorblindMode {
    NONE = 0,
    PROTANOPIA = 1,   // Red-blind
    DEUTERANOPIA = 2, // Green-blind
    TRITANOPIA = 3    // Blue-blind
};

class GameSettings {
  public:
    static GameSettings &getInstance() {
        static GameSettings instance;
        return instance;
    }

    // Key mapping
    void setKey(GameAction action, int key);
    int getKey(GameAction action) const;
    std::string getKeyName(int key) const;

    // Colorblind mode
    void setColorblindMode(ColorblindMode mode);
    ColorblindMode getColorblindMode() const;
    std::string getColorblindModeName() const;

    // Color adjustment for colorblind mode
    void adjustColor(int &r, int &g, int &b) const;

    // Persistence
    void save();
    void load();

    // Reset to defaults
    void resetToDefaults();

    // Check if a key is used for an action
    bool isActionKey(int key, GameAction action) const;

  private:
    GameSettings();
    ~GameSettings() = default;
    GameSettings(const GameSettings &) = delete;
    GameSettings &operator=(const GameSettings &) = delete;

    void setDefaultKeys();

    std::unordered_map<GameAction, int> _keyMappings;
    ColorblindMode _colorblindMode = ColorblindMode::NONE;

    static constexpr const char *SETTINGS_FILE = "game_settings.cfg";
};

#endif // GAMESETTINGS_HPP
