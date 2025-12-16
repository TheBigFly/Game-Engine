#ifndef SYS_DRAWTEXT_HPP
#define SYS_DRAWTEXT_HPP

#include "ISystem.hpp"

namespace graphical_rtype {
    class GraphicalLibrary;
}

namespace ecs {
    namespace system {
        class TextRenderer : public ISystem {
            public:
                TextRenderer(graphical_rtype::GraphicalLibrary& graphLib);
                void tick_run(Registry &registry) override;

            private:
                graphical_rtype::GraphicalLibrary& _graphicalLib;
        };
    }
}
#endif
