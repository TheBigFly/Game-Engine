class Registry; // Forward declaration


class ISystem {
public:

    virtual ~ISystem() = default;

    virtual void operator()(Registry &registry) = 0;
};
