#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    class Engine {

    public:
        Engine() = delete;

        static void Initialize();
        static void Run();
        static void Shutdown();

    };

}
