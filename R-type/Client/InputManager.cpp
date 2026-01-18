/*
** EPITECH PROJECT, 2025
** RType
** File description:
** InputManager - Centralized input handling implementation
*/

#include "InputManager.hpp"

namespace Key = graphical_rtype::Key;

InputManager::InputManager(graphical_rtype::IGraphicalLIbrary &graphical) : _graphical(graphical) {
    trackKey(Key::Escape);
    trackKey(Key::Space);
    trackKey(Key::Enter);
    trackMouseButton(0);
}

void InputManager::update() {
    for (int key : _trackedKeys) {
        _previousKeyState[key] = _currentKeyState[key];
        _currentKeyState[key] = _graphical.isBeingPressed(key);
    }

    for (int button : _trackedMouseButtons) {
        _previousMouseState[button] = _currentMouseState[button];
        _currentMouseState[button] = _graphical.isMouseButtonPressed(button);
    }
}

bool InputManager::getState(const std::unordered_map<int, bool> &stateMap, int id) const {
    auto it = stateMap.find(id);
    return (it != stateMap.end()) ? it->second : false;
}

bool InputManager::isKeyJustPressed(int key) const {
    return getState(_currentKeyState, key) && !getState(_previousKeyState, key);
}

bool InputManager::isKeyHeld(int key) const { return getState(_currentKeyState, key); }

bool InputManager::isKeyJustReleased(int key) const {
    return !getState(_currentKeyState, key) && getState(_previousKeyState, key);
}

bool InputManager::isMouseButtonJustPressed(int button) const {
    return getState(_currentMouseState, button) && !getState(_previousMouseState, button);
}

bool InputManager::isMouseButtonHeld(int button) const {
    return getState(_currentMouseState, button);
}

bool InputManager::isMouseButtonJustReleased(int button) const {
    return !getState(_currentMouseState, button) && getState(_previousMouseState, button);
}

void InputManager::trackKey(int key) {
    if (_trackedKeys.find(key) != _trackedKeys.end()) {
        return;
    }
    _trackedKeys.insert(key);
    _currentKeyState[key] = false;
    _previousKeyState[key] = false;
}

void InputManager::trackMouseButton(int button) {
    if (_trackedMouseButtons.find(button) != _trackedMouseButtons.end()) {
        return;
    }
    _trackedMouseButtons.insert(button);
    _currentMouseState[button] = false;
    _previousMouseState[button] = false;
}