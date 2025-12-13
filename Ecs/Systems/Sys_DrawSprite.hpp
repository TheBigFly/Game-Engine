#ifndef SYS_DRAWSPRITE_HPP
#define SYS_DRAWSPRITE_HPP

#include "ISystem.hpp"

namespace graphical_rtype {
    class GraphicalLibrary;
}

namespace ecs {
    namespace system {
        class DrawSprite : public ISystem {
            public:
                DrawSprite(graphical_rtype::GraphicalLibrary& graphLib);
                void tick_run(Registry &registry) override;

            private:
                graphical_rtype::GraphicalLibrary& _graphicalLib;
        };
    }
}
#endif
