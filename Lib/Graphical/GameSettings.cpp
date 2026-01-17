/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameSettings - Implementation
*/

#include "GameSettings.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace Key = graphical_rtype::Key;

GameSettings::GameSettings() {
    setDefaultKeys();
    load();
}

void GameSettings::setDefaultKeys() {
    _keyMappings[GameAction::MOVE_UP] = Key::Up;
    _keyMappings[GameAction::MOVE_DOWN] = Key::Down;
    _keyMappings[GameAction::MOVE_LEFT] = Key::Left;
    _keyMappings[GameAction::MOVE_RIGHT] = Key::Right;
    _keyMappings[GameAction::ACTION_PRIMARY] = Key::Space;
    _keyMappings[GameAction::ACTION_SECONDARY] = Key::LShift;
}

void GameSettings::setKey(GameAction action, int key) { _keyMappings[action] = key; }

int GameSettings::getKey(GameAction action) const {
    auto it = _keyMappings.find(action);
    if (it != _keyMappings.end()) {
        return it->second;
    }
    return -1;
}

std::string GameSettings::getKeyName(int key) const {
    switch (key) {
        case Key::Up:
            return "UP";
        case Key::Down:
            return "DOWN";
        case Key::Left:
            return "LEFT";
        case Key::Right:
            return "RIGHT";
        case Key::Space:
            return "SPACE";
        case Key::Enter:
            return "ENTER";
        case Key::Escape:
            return "ESC";
        case Key::Backspace:
            return "BACKSPACE";
        case Key::LShift:
            return "L-SHIFT";
        case Key::RShift:
            return "R-SHIFT";
        default:
            if (key >= 'A' && key <= 'Z') {
                return std::string(1, static_cast<char>(key));
            }
            if (key >= 'a' && key <= 'z') {
                return std::string(1, static_cast<char>(key - 32));
            }
            return "KEY " + std::to_string(key);
    }
}

void GameSettings::setColorblindMode(ColorblindMode mode) { _colorblindMode = mode; }

ColorblindMode GameSettings::getColorblindMode() const { return _colorblindMode; }

std::string GameSettings::getColorblindModeName() const {
    switch (_colorblindMode) {
        case ColorblindMode::NONE:
            return "Normal";
        case ColorblindMode::PROTANOPIA:
            return "Protanopia (Red-blind)";
        case ColorblindMode::DEUTERANOPIA:
            return "Deuteranopia (Green-blind)";
        case ColorblindMode::TRITANOPIA:
            return "Tritanopia (Blue-blind)";
        default:
            return "Unknown";
    }
}

void GameSettings::adjustColor(int &r, int &g, int &b) const {
    // Apply color shift multipliers to help colorblind users distinguish elements
    // Multipliers preserve relative brightness while shifting hue
    float multR = 1.0f, multG = 1.0f, multB = 1.0f;

    switch (_colorblindMode) {
        case ColorblindMode::NONE:
            return; // No change
        case ColorblindMode::PROTANOPIA:
            // Red-blind: Reduce red, boost blue
            multR = 0.7f;
            multG = 1.0f;
            multB = 1.3f;
            break;
        case ColorblindMode::DEUTERANOPIA:
            // Green-blind: Reduce green, boost blue
            multR = 1.0f;
            multG = 0.7f;
            multB = 1.3f;
            break;
        case ColorblindMode::TRITANOPIA:
            // Blue-blind: Reduce blue, boost red
            multR = 1.3f;
            multG = 1.0f;
            multB = 0.7f;
            break;
    }

    r = std::clamp(static_cast<int>(r * multR), 0, 255);
    g = std::clamp(static_cast<int>(g * multG), 0, 255);
    b = std::clamp(static_cast<int>(b * multB), 0, 255);
}

void GameSettings::save() {
    std::ofstream file(SETTINGS_FILE);
    if (!file.is_open()) {
        std::cerr << "[GameSettings] Failed to save settings" << std::endl;
        return;
    }

    file << "# Game Settings\n";
    file << "move_up=" << _keyMappings[GameAction::MOVE_UP] << "\n";
    file << "move_down=" << _keyMappings[GameAction::MOVE_DOWN] << "\n";
    file << "move_left=" << _keyMappings[GameAction::MOVE_LEFT] << "\n";
    file << "move_right=" << _keyMappings[GameAction::MOVE_RIGHT] << "\n";
    file << "action_primary=" << _keyMappings[GameAction::ACTION_PRIMARY] << "\n";
    file << "action_secondary=" << _keyMappings[GameAction::ACTION_SECONDARY] << "\n";
    file << "colorblind_mode=" << static_cast<int>(_colorblindMode) << "\n";

    file.close();
    std::cout << "[GameSettings] Settings saved" << std::endl;
}

void GameSettings::load() {
    std::ifstream file(SETTINGS_FILE);
    if (!file.is_open()) {
        std::cout << "[GameSettings] No settings file found, using defaults" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        size_t pos = line.find('=');
        if (pos == std::string::npos)
            continue;

        std::string key = line.substr(0, pos);
        int value = std::stoi(line.substr(pos + 1));

        if (key == "move_up")
            _keyMappings[GameAction::MOVE_UP] = value;
        else if (key == "move_down")
            _keyMappings[GameAction::MOVE_DOWN] = value;
        else if (key == "move_left")
            _keyMappings[GameAction::MOVE_LEFT] = value;
        else if (key == "move_right")
            _keyMappings[GameAction::MOVE_RIGHT] = value;
        else if (key == "action_primary")
            _keyMappings[GameAction::ACTION_PRIMARY] = value;
        else if (key == "action_secondary")
            _keyMappings[GameAction::ACTION_SECONDARY] = value;
        else if (key == "colorblind_mode")
            _colorblindMode = static_cast<ColorblindMode>(value);
    }

    file.close();
    std::cout << "[GameSettings] Settings loaded" << std::endl;
}

void GameSettings::resetToDefaults() {
    setDefaultKeys();
    _colorblindMode = ColorblindMode::NONE;
    std::cout << "[GameSettings] Reset to defaults" << std::endl;
}

bool GameSettings::isActionKey(int key, GameAction action) const {
    auto it = _keyMappings.find(action);
    return it != _keyMappings.end() && it->second == key;
}
