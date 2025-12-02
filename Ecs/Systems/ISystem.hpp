#ifndef ISYSTEM_HPP
#define ISYSTEM_HPP

// Registry uses System_Manager which uses ISystem (circle call)
class Registry;

class ISystem {
public:

    virtual ~ISystem() = default;

    virtual void tick_run(Registry &registry) = 0;
};

#endif
