#ifndef SYS_DRAWTEXT_HPP
#define SYS_DRAWTEXT_HPP

#include "ISystem.hpp"

#ifdef DrawText
#undef DrawText
#endif

namespace graphical_rtype {
    class GraphicalLibrary;
}

namespace ecs {
    namespace system {
        class DrawText : public ISystem {
            public:
                DrawText(graphical_rtype::GraphicalLibrary& graphLib);
                void tick_run(Registry &registry) override;

            private:
                graphical_rtype::GraphicalLibrary& _graphicalLib;
        };
    }
}
#endif
