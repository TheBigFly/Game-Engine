#ifndef COMP_SCROLLING_HPP
#define COMP_SCROLLING_HPP

namespace ecs {
namespace component {

struct Scrolling {
    float speedX;
    float speedY;
    float resetThreshold;
    float resetOffset;
    bool isBackground;

    Scrolling(float _speedX = -100.0f, float _speedY = 0.0f, float _resetThreshold = -800.0f,
              float _resetOffset = 1600.0f, bool _isBackground = true)
        : speedX(_speedX), speedY(_speedY), resetThreshold(_resetThreshold),
          resetOffset(_resetOffset), isBackground(_isBackground) {}
};

} // namespace component
} // namespace ecs

#endif // COMP_SCROLLING_HPP
