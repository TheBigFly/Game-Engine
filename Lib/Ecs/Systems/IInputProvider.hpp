/*
** EPITECH PROJECT, 2025
** RType
** File description:
** IInputProvider - Interface for input handling abstraction
*/

#ifndef IINPUTPROVIDER_HPP
#define IINPUTPROVIDER_HPP

namespace ecs {
namespace system {

class IInputProvider {
  public:
    virtual ~IInputProvider() = default;

    virtual bool isKeyJustPressed(int key) const = 0;
    virtual bool isKeyHeld(int key) const = 0;
    virtual bool isKeyJustReleased(int key) const = 0;

    virtual bool isMouseButtonJustPressed(int button) const = 0;
    virtual bool isMouseButtonHeld(int button) const = 0;
    virtual bool isMouseButtonJustReleased(int button) const = 0;
};

} // namespace system
} // namespace ecs

#endif // IINPUTPROVIDER_HPP
