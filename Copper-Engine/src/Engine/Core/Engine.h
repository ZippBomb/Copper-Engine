#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    class Window;

    class Engine {

    public:
        Engine() = delete;

        static void Initialize();
        static void Run();
        static void Shutdown();

        static Window* GetWindow();

    };

}
