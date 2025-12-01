#ifndef ISYSTEM_HPP
#define ISYSTEM_HPP

#include <cstddef>

class Registry;

class ISystem {
public:

    virtual ~ISystem() = default;

    virtual void tick_run(Registry &registry) = 0;
};

#endif

