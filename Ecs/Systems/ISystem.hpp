class ISystem {
public:

    virtual ~ISystem() = default;

    virtual void operator()(Registry &registry, size_t entity) = 0;
};
