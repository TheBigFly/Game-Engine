/*
** EPITECH PROJECT, 2025
** RType
** File description:
** InputManager - Centralized input handling
*/

#ifndef INPUTMANAGER_HPP
#define INPUTMANAGER_HPP

#include "Ecs/Systems/IInputProvider.hpp"
#include "Graphical/GraphicalLibrary.hpp"
#include <unordered_map>
#include <unordered_set>

class InputManager : public ecs::system::IInputProvider {
  public:
    explicit InputManager(graphical_rtype::IGraphicalLIbrary &graphical);
    ~InputManager() override = default;

    void update();

    bool isKeyJustPressed(int key) const override;
    bool isKeyHeld(int key) const override;
    bool isKeyJustReleased(int key) const override;

    bool isMouseButtonJustPressed(int button) const override;
    bool isMouseButtonHeld(int button) const override;
    bool isMouseButtonJustReleased(int button) const override;

    void trackKey(int key);
    void trackMouseButton(int button);

  private:
    bool getState(const std::unordered_map<int, bool> &stateMap, int id) const;

    graphical_rtype::IGraphicalLIbrary &_graphical;

    std::unordered_set<int> _trackedKeys;
    std::unordered_map<int, bool> _currentKeyState;
    std::unordered_map<int, bool> _previousKeyState;

    std::unordered_set<int> _trackedMouseButtons;
    std::unordered_map<int, bool> _currentMouseState;
    std::unordered_map<int, bool> _previousMouseState;
};

#endif // INPUTMANAGER_HPP