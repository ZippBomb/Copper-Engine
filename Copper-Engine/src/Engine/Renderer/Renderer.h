#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    class Renderer {

    public:
        Renderer() = delete;

        static void Initialize();
        static void Render();
        static void Shutdown();

    };

}
